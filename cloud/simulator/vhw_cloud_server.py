#!/usr/bin/env python3
# =============================================================================
# Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
# Unauthorized copying, distribution, or modification is strictly prohibited.
# =============================================================================

"""
Cloud Virtual Hardware Simulator (AWS / GCP / Docker)
=====================================================
FastAPI REST service simulating ESP32/nRF52840 GPIO, sensors, and actuators.
Deploy to AWS ECS, Google Cloud Run, or local Docker — no physical hardware.

Requirements: MAT-REQ-016, MAT-REQ-017, MAT-REQ-018
"""

from __future__ import annotations

import json
import os
import time
from dataclasses import dataclass, field
from enum import IntEnum
from typing import Dict

from fastapi import FastAPI, HTTPException
from pydantic import BaseModel, Field

APP_VERSION = "1.0.0"
DEFAULT_PORT = int(os.environ.get("PORT", "8080"))
KAFKA_BOOTSTRAP = os.environ.get("KAFKA_BOOTSTRAP_SERVERS", "")

_kafka_producer = None


def _get_kafka_producer():
    """Lazy-init Kafka producer (optional — enabled when KAFKA_BOOTSTRAP_SERVERS is set)."""
    global _kafka_producer
    if not KAFKA_BOOTSTRAP:
        return None
    if _kafka_producer is None:
        try:
            from kafka import KafkaProducer
            _kafka_producer = KafkaProducer(
                bootstrap_servers=KAFKA_BOOTSTRAP.split(","),
                value_serializer=lambda v: json.dumps(v).encode("utf-8"),
                key_serializer=lambda k: k.encode("utf-8") if k else None,
            )
        except Exception as exc:
            print(f"[KAFKA] Producer init failed: {exc}")
            return None
    return _kafka_producer


def publish_kafka_event(topic: str, key: str, payload: dict) -> None:
    """Publish Matter event to Kafka for hands-on streaming lab exercises."""
    producer = _get_kafka_producer()
    if producer is None:
        return
    try:
        producer.send(topic, key=key, value=payload)
        producer.flush(timeout=5)
    except Exception as exc:
        print(f"[KAFKA] Publish to {topic} failed: {exc}")


class GpioDirection(IntEnum):
    INPUT = 0
    OUTPUT = 1


class SensorType(IntEnum):
    TEMPERATURE = 0
    HUMIDITY = 1
    OCCUPANCY = 2
    ILLUMINANCE = 3


class ActuatorType(IntEnum):
    RELAY = 0
    DIMMER = 1
    LOCK = 2


@dataclass
class DeviceState:
    """In-memory virtual device state for one cloud lab board."""

    gpio_levels: Dict[int, bool] = field(default_factory=dict)
    gpio_dirs: Dict[int, int] = field(default_factory=dict)
    sensor_values: Dict[int, float] = field(default_factory=lambda: {
        SensorType.TEMPERATURE: 22.5,
        SensorType.HUMIDITY: 45.0,
        SensorType.OCCUPANCY: 0.0,
        SensorType.ILLUMINANCE: 350.0,
    })
    actuator_setpoints: Dict[str, float] = field(default_factory=dict)


class GpioWriteRequest(BaseModel):
    level: bool
    direction: int = Field(default=GpioDirection.OUTPUT)


class ActuatorRequest(BaseModel):
    type: int
    channel: int
    setpoint: float


app = FastAPI(
    title="Matter/Thread Cloud Virtual Hardware Simulator",
    version=APP_VERSION,
    description="No-hardware GPIO, sensor, and actuator API for training labs",
)

_devices: Dict[str, DeviceState] = {}


def _get_device(device_id: str) -> DeviceState:
    if device_id not in _devices:
        _devices[device_id] = DeviceState()
    return _devices[device_id]


@app.get("/health")
def health() -> dict:
    """Health check for AWS ALB / GCP Cloud Run probes."""
    return {
        "status": "ok",
        "service": "vhw-cloud-simulator",
        "version": APP_VERSION,
        "copyright": "Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.",
        "author": "Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd",
        "provider": os.environ.get("MTT_CLOUD_PROVIDER", "local"),
        "kafka": bool(KAFKA_BOOTSTRAP),
        "devices": len(_devices),
    }


@app.get("/api/v1/devices/{device_id}/gpio/{pin}")
def gpio_read(device_id: str, pin: int) -> dict:
    """Read virtual GPIO pin level from cloud simulator."""
    dev = _get_device(device_id)
    return {
        "device_id": device_id,
        "pin": pin,
        "level": dev.gpio_levels.get(pin, False),
        "direction": dev.gpio_dirs.get(pin, GpioDirection.INPUT),
    }


@app.post("/api/v1/devices/{device_id}/gpio/{pin}")
def gpio_write(device_id: str, pin: int, body: GpioWriteRequest) -> dict:
    """Write virtual GPIO pin — mirrors Matter actuator command path."""
    dev = _get_device(device_id)
    dev.gpio_dirs[pin] = body.direction
    dev.gpio_levels[pin] = body.level
    publish_kafka_event("matter.telemetry", device_id, {
        "device_id": device_id, "event_type": "gpio_write",
        "pin": pin, "level": body.level, "timestamp_ms": int(time.time() * 1000),
        "source": "simulator",
    })
    return {"device_id": device_id, "pin": pin, "level": body.level, "synced": True}


@app.get("/api/v1/devices/{device_id}/sensors/{sensor_type}")
def sensor_read(device_id: str, sensor_type: int) -> dict:
    """Read virtual sensor value for Matter cluster update."""
    if sensor_type not in range(4):
        raise HTTPException(status_code=400, detail="Invalid sensor type")
    dev = _get_device(device_id)
    value = dev.sensor_values.get(sensor_type, 0.0)
    ts = int(time.time() * 1000)
    publish_kafka_event("matter.telemetry", device_id, {
        "device_id": device_id, "event_type": "sensor_read",
        "sensor_type": sensor_type, "value": value,
        "timestamp_ms": ts, "source": "simulator",
    })
    return {
        "device_id": device_id,
        "type": sensor_type,
        "value": value,
        "timestamp_ms": ts,
        "valid": True,
    }


@app.post("/api/v1/devices/{device_id}/actuators")
def actuator_execute(device_id: str, body: ActuatorRequest) -> dict:
    """Execute virtual actuator command from Matter Interaction Model."""
    dev = _get_device(device_id)
    key = f"{body.type}:{body.channel}"
    dev.actuator_setpoints[key] = body.setpoint

    if body.type == ActuatorType.RELAY:
        dev.gpio_dirs[body.channel] = GpioDirection.OUTPUT
        dev.gpio_levels[body.channel] = body.setpoint >= 0.5

    publish_kafka_event("matter.commands", device_id, {
        "device_id": device_id, "actuator_type": body.type,
        "channel": body.channel, "setpoint": body.setpoint,
        "timestamp_ms": int(time.time() * 1000), "source": "simulator",
    })
    return {"device_id": device_id, "executed": True, "setpoint": body.setpoint}


if __name__ == "__main__":
    import uvicorn

    uvicorn.run(app, host="0.0.0.0", port=DEFAULT_PORT)
