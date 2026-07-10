// =============================================================================
// Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
// Author: Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
// Unauthorized copying, distribution, or modification is strictly prohibited.
// =============================================================================

/**
 * @file    consumer.go
 * @brief   Matter commissioning events Kafka consumer (Go)
 * @details Hands-on Kafka training for Kubernetes deployments on AWS EKS
 *          and GCP GKE. Consumes matter.commissioning topic.
 *
 * @req     MAT-REQ-008, MAT-REQ-032
 */

package main

import (
	"context"
	"encoding/json"
	"fmt"
	"os"
	"os/signal"
	"syscall"
	"time"

	"github.com/segmentio/kafka-go"
)

// CommissioningEvent represents a Matter commissioning event on Kafka.
type CommissioningEvent struct {
	DeviceID   string `json:"device_id"`
	Method     string `json:"method"`
	QRPayload  string `json:"qr_payload,omitempty"`
	ManualCode string `json:"manual_code,omitempty"`
	Status     string `json:"status"`
	Timestamp  int64  `json:"timestamp_ms"`
	Source     string `json:"source"`
}

// envOrDefault returns environment variable or fallback value.
func envOrDefault(key, fallback string) string {
	if v := os.Getenv(key); v != "" {
		return v
	}
	return fallback
}

// publishSampleEvent publishes a demo commissioning event for lab exercises.
func publishSampleEvent(brokers, topic string) error {
	writer := &kafka.Writer{
		Addr:     kafka.TCP(brokers),
		Topic:    topic,
		Balancer: &kafka.LeastBytes{},
	}
	defer writer.Close()

	event := CommissioningEvent{
		DeviceID:   "virtual-esp32-001",
		Method:     "qr_code",
		QRPayload:  "MT:Y.K90SJ.5489G00202020210F0080010000FFF1",
		Status:     "completed",
		Timestamp:  time.Now().UnixMilli(),
		Source:     "go-producer",
	}

	payload, err := json.Marshal(event)
	if err != nil {
		return err
	}

	ctx, cancel := context.WithTimeout(context.Background(), 10*time.Second)
	defer cancel()

	if err := writer.WriteMessages(ctx, kafka.Message{
		Key:   []byte(event.DeviceID),
		Value: payload,
	}); err != nil {
		return err
	}

	fmt.Printf("[GO-PRODUCER] Published commissioning event to %s\n", topic)
	return nil
}

// consumeCommissioningEvents reads Matter commissioning events from Kafka.
func consumeCommissioningEvents(brokers, topic, groupID string) error {
	reader := kafka.NewReader(kafka.ReaderConfig{
		Brokers:  []string{brokers},
		Topic:    topic,
		GroupID:  groupID,
		MinBytes: 1,
		MaxBytes: 10e6,
		MaxWait:  2 * time.Second,
	})
	defer reader.Close()

	ctx, cancel := context.WithCancel(context.Background())
	defer cancel()

	sigCh := make(chan os.Signal, 1)
	signal.Notify(sigCh, syscall.SIGINT, syscall.SIGTERM)

	fmt.Printf("[GO-CONSUMER] Listening on %s (group=%s)\n", topic, groupID)

	idleCount := 0
	for idleCount < 10 {
		select {
		case <-sigCh:
			fmt.Println("[GO-CONSUMER] Shutdown signal received")
			return nil
		default:
		}

		msg, err := reader.ReadMessage(ctx)
		if err != nil {
			if ctx.Err() != nil {
				return nil
			}
			idleCount++
			continue
		}
		idleCount = 0

		var event CommissioningEvent
		if err := json.Unmarshal(msg.Value, &event); err != nil {
			fmt.Printf("[GO-CONSUMER] raw partition=%d offset=%d value=%s\n",
				msg.Partition, msg.Offset, string(msg.Value))
			continue
		}

		fmt.Printf("[GO-CONSUMER] partition=%d device=%s method=%s status=%s\n",
			msg.Partition, event.DeviceID, event.Method, event.Status)
	}

	fmt.Println("[GO-CONSUMER] Done (idle timeout)")
	return nil
}

// main entry point for Go Kafka client.
func main() {
	brokers := envOrDefault("KAFKA_BOOTSTRAP_SERVERS", "localhost:9092")
	topic := envOrDefault("KAFKA_TOPIC", "matter.commissioning")
	groupID := envOrDefault("KAFKA_GROUP_ID", "mtt-go-consumer")
	mode := envOrDefault("KAFKA_MODE", "consume")

	fmt.Println("=== Matter Kafka Go Client ===")
	fmt.Printf("Bootstrap: %s\n", brokers)
	fmt.Printf("Topic:     %s\n", topic)
	fmt.Printf("Mode:      %s\n", mode)

	var err error
	if mode == "produce" {
		err = publishSampleEvent(brokers, topic)
	} else {
		err = consumeCommissioningEvents(brokers, topic, groupID)
	}

	if err != nil {
		fmt.Fprintf(os.Stderr, "error: %v\n", err)
		os.Exit(1)
	}
}
