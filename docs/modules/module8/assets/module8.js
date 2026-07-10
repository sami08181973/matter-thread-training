/**
 * Module 8 Capstone GUI
 * Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd.
 */

const DEVICES = [
  { id: "light", name: "Smart Light", commissioned: false, state: "off" },
  { id: "plug", name: "Smart Plug", commissioned: false, state: "off" },
  { id: "sensor", name: "Env Sensor", commissioned: false, state: "22.0°C" },
];

let phase = 0;

function renderDevices() {
  const el = document.getElementById("device-panel");
  if (!el) return;
  el.innerHTML = DEVICES.map((d) => {
    const cls = d.commissioned ? "device-card active" : "device-card";
    const status = d.commissioned ? "commissioned" : "pending";
    return `<div class="${cls}"><strong>${d.name}</strong><br><small>${status}</small><br>${d.state}</div>`;
  }).join("");
}

function updateStatus() {
  const el = document.getElementById("capstone-status");
  if (!el) return;
  const labels = [
    "Capstone: Not started",
    "Smart Home initialized",
    "Thread mesh + OTBR running",
    "All devices commissioned",
    "E2E validation PASSED",
  ];
  el.textContent = labels[phase] || labels[0];
}

function log(msg) {
  const el = document.getElementById("capstone-console");
  if (el) el.textContent += `\n> ${msg}`;
}

function bindControls() {
  document.getElementById("btn-init-home")?.addEventListener("click", () => {
    phase = 1;
    log("capstone_smart_home_init() — Light + Plug + Sensor");
    updateStatus();
  });

  document.getElementById("btn-start-thread")?.addEventListener("click", () => {
    if (phase < 1) return;
    phase = 2;
    log("Thread MatterIoT-Mesh formed — 4 devices joined");
    log("OTBR started — NAT64 + DNS-SD");
    updateStatus();
  });

  document.getElementById("btn-commission")?.addEventListener("click", () => {
    if (phase < 2) return;
    DEVICES.forEach((d) => { d.commissioned = true; });
    phase = 3;
    renderDevices();
    log("PASE/CASE commissioning complete for 3 endpoints");
    updateStatus();
  });

  document.getElementById("btn-e2e")?.addEventListener("click", () => {
    if (phase < 3) return;
    DEVICES[0].state = "ON dim=200";
    DEVICES[1].state = "ON";
    DEVICES[2].state = "22.5°C";
    phase = 4;
    renderDevices();
    log("E2E: Light ON, Plug ON, Sensor read OK");
    log("MAT-REQ-036/038 validation PASSED");
    updateStatus();
  });
}

document.addEventListener("DOMContentLoaded", () => {
  renderDevices();
  updateStatus();
  bindControls();
});
