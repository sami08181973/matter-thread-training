/**
 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

package com.matter.training.kafka;

import com.google.gson.JsonObject;
import com.google.gson.JsonParser;
import org.apache.kafka.clients.consumer.ConsumerConfig;
import org.apache.kafka.clients.consumer.ConsumerRecord;
import org.apache.kafka.clients.consumer.ConsumerRecords;
import org.apache.kafka.clients.consumer.KafkaConsumer;
import org.apache.kafka.clients.producer.KafkaProducer;
import org.apache.kafka.clients.producer.ProducerConfig;
import org.apache.kafka.clients.producer.ProducerRecord;
import org.apache.kafka.common.serialization.StringDeserializer;
import org.apache.kafka.common.serialization.StringSerializer;

import java.time.Duration;
import java.util.Collections;
import java.util.Properties;
import java.util.UUID;

/**
 * MatterTelemetryConsumer — consumes Matter device telemetry from Kafka.
 *
 * <p>Hands-on training for Apache Kafka on Kubernetes (AWS EKS / GCP GKE).
 * Subscribes to {@code matter.telemetry} and logs sensor/GPIO events.</p>
 *
 * <p>Environment variables:</p>
 * <ul>
 *   <li>{@code KAFKA_BOOTSTRAP_SERVERS} — broker list (default localhost:9092)</li>
 *   <li>{@code KAFKA_TOPIC} — topic name (default matter.telemetry)</li>
 *   <li>{@code KAFKA_GROUP_ID} — consumer group (default mtt-java-consumer)</li>
 * </ul>
 *
 * @req MAT-REQ-032
 */
public class MatterTelemetryConsumer {

    private static final String DEFAULT_BOOTSTRAP = "localhost:9092";
    private static final String DEFAULT_TOPIC = "matter.telemetry";
    private static final String DEFAULT_GROUP = "mtt-java-consumer";

    /**
     * Build Kafka consumer properties from environment.
     *
     * @return configured Properties for String key/value consumer
     */
    private static Properties consumerProperties() {
        Properties props = new Properties();
        props.put(ConsumerConfig.BOOTSTRAP_SERVERS_CONFIG,
                env("KAFKA_BOOTSTRAP_SERVERS", DEFAULT_BOOTSTRAP));
        props.put(ConsumerConfig.GROUP_ID_CONFIG,
                env("KAFKA_GROUP_ID", DEFAULT_GROUP));
        props.put(ConsumerConfig.KEY_DESERIALIZER_CLASS_CONFIG,
                StringDeserializer.class.getName());
        props.put(ConsumerConfig.VALUE_DESERIALIZER_CLASS_CONFIG,
                StringDeserializer.class.getName());
        props.put(ConsumerConfig.AUTO_OFFSET_RESET_CONFIG, "earliest");
        props.put(ConsumerConfig.ENABLE_AUTO_COMMIT_CONFIG, "true");
        return props;
    }

  /**
     * Build Kafka producer properties for demo publish loop.
     *
     * @return configured Properties for String key/value producer
     */
    private static Properties producerProperties() {
        Properties props = new Properties();
        props.put(ProducerConfig.BOOTSTRAP_SERVERS_CONFIG,
                env("KAFKA_BOOTSTRAP_SERVERS", DEFAULT_BOOTSTRAP));
        props.put(ProducerConfig.KEY_SERIALIZER_CLASS_CONFIG,
                StringSerializer.class.getName());
        props.put(ProducerConfig.VALUE_SERIALIZER_CLASS_CONFIG,
                StringSerializer.class.getName());
        props.put(ProducerConfig.ACKS_CONFIG, "all");
        return props;
    }

    private static String env(String key, String defaultValue) {
        String val = System.getenv(key);
        return (val != null && !val.isBlank()) ? val : defaultValue;
    }

    /**
     * Publish a sample Matter telemetry event (training demo).
     *
     * @param producer active KafkaProducer
     * @param topic    target topic
     */
    private static void publishSampleTelemetry(KafkaProducer<String, String> producer,
                                               String topic) {
        JsonObject event = new JsonObject();
        event.addProperty("device_id", "virtual-esp32-001");
        event.addProperty("event_type", "temperature");
        event.addProperty("value", 22.5);
        event.addProperty("unit", "celsius");
        event.addProperty("timestamp_ms", System.currentTimeMillis());
        event.addProperty("source", "java-producer");

        producer.send(new ProducerRecord<>(topic, "virtual-esp32-001", event.toString()));
        producer.flush();
        System.out.println("[JAVA-PRODUCER] Published sample telemetry to " + topic);
    }

    /**
     * Application entry point — consume Matter telemetry from Kafka.
     *
     * @param args CLI arguments (unused; config via environment)
     */
    public static void main(String[] args) {
        String topic = env("KAFKA_TOPIC", DEFAULT_TOPIC);
        String mode = env("KAFKA_MODE", "consume");

        System.out.println("=== Matter Kafka Java Client ===");
        System.out.println("Bootstrap: " + env("KAFKA_BOOTSTRAP_SERVERS", DEFAULT_BOOTSTRAP));
        System.out.println("Topic:     " + topic);
        System.out.println("Mode:      " + mode);

        if ("produce".equals(mode)) {
            try (KafkaProducer<String, String> producer =
                         new KafkaProducer<>(producerProperties())) {
                publishSampleTelemetry(producer, topic);
            }
            return;
        }

        try (KafkaConsumer<String, String> consumer =
                     new KafkaConsumer<>(consumerProperties())) {
            consumer.subscribe(Collections.singletonList(topic));
            System.out.println("[JAVA-CONSUMER] Waiting for messages on " + topic + "...");

            int emptyPolls = 0;
            while (emptyPolls < 10) {
                ConsumerRecords<String, String> records =
                        consumer.poll(Duration.ofSeconds(2));

                if (records.isEmpty()) {
                    emptyPolls++;
                    continue;
                }
                emptyPolls = 0;

                for (ConsumerRecord<String, String> record : records) {
                    System.out.printf("[JAVA-CONSUMER] partition=%d offset=%d key=%s%n",
                            record.partition(), record.offset(), record.key());
                    try {
                        JsonObject json = JsonParser.parseString(record.value())
                                .getAsJsonObject();
                        System.out.println("[JAVA-CONSUMER] event=" + json);
                    } catch (Exception e) {
                        System.out.println("[JAVA-CONSUMER] raw=" + record.value());
                    }
                }
            }
            System.out.println("[JAVA-CONSUMER] Done (no more messages)");
        }
    }
}
