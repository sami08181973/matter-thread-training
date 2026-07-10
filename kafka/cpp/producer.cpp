/**
 * @file    producer.cpp
 * @brief   Matter actuator command Kafka producer (C++ / librdkafka)
 * @details Publishes Matter command events to matter.commands topic.
 *          Hands-on training for Kafka on Kubernetes (AWS EKS / GCP GKE).
 *
 * @req     MAT-REQ-018, MAT-REQ-032
 * @tool    Apache Kafka, librdkafka
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#include <librdkafka/rdkafkacpp.h>

#include <cstdlib>
#include <cstring>
#include <ctime>
#include <iostream>
#include <string>

/**
 * @brief   Read environment variable with default fallback
 *
 * @param[in] key      Environment variable name
 * @param[in] fallback Default value if unset
 *
 * @return  Configured string value
 */
static std::string env_or_default(const char *key, const char *fallback)
{
    const char *val = std::getenv(key);
    return (val != nullptr && val[0] != '\0') ? std::string(val) : std::string(fallback);
}

/**
 * @brief   Publish a sample Matter actuator command to Kafka
 *
 * @details JSON payload mirrors Matter On/Off cluster Invoke command.
 *
 * @param[in] brokers  Kafka bootstrap servers
 * @param[in] topic    Target topic (matter.commands)
 *
 * @return  0 on success, 1 on failure
 *
 * @req     MAT-REQ-018
 */
static int publish_sample_command(const std::string &brokers, const std::string &topic)
{
    std::string errstr;
    RdKafka::Conf *conf = RdKafka::Conf::create(RdKafka::Conf::CONF_GLOBAL);

    if (conf->set("bootstrap.servers", brokers, errstr) != RdKafka::Conf::CONF_OK) {
        std::cerr << "[CPP-PRODUCER] Config error: " << errstr << "\n";
        return 1;
    }

    RdKafka::Producer *producer = RdKafka::Producer::create(conf, errstr);
    delete conf;

    if (producer == nullptr) {
        std::cerr << "[CPP-PRODUCER] Failed to create producer: " << errstr << "\n";
        return 1;
    }

    /*
     * Block: Matter command event payload
     * -----------------------------------
     * Published when actuator commands are invoked via Interaction Model.
     */
    const std::string payload =
        R"({"device_id":"virtual-esp32-001","cluster":"OnOff","command":"On",)"
        R"("endpoint":1,"setpoint":1.0,"timestamp_ms":)" +
        std::to_string(static_cast<long long>(time(nullptr)) * 1000) +
        R"(,"source":"cpp-producer"})";

    RdKafka::ErrorCode resp = producer->produce(
        topic, RdKafka::Topic::PARTITION_UA,
        RdKafka::Producer::RK_MSG_COPY,
        const_cast<char *>(payload.c_str()), payload.size(),
        "virtual-esp32-001", 17,
        0, nullptr, nullptr);

    if (resp != RdKafka::ERR_NO_ERROR) {
        std::cerr << "[CPP-PRODUCER] Produce failed: " << RdKafka::err2str(resp) << "\n";
        delete producer;
        return 1;
    }

    producer->flush(10000);
    std::cout << "[CPP-PRODUCER] Published command to " << topic << "\n";
    std::cout << "[CPP-PRODUCER] payload=" << payload << "\n";

    delete producer;
    RdKafka::wait_destroyed(5000);
    return 0;
}

/**
 * @brief   Application entry point
 *
 * @param[in] argc  Argument count
 * @param[in] argv  Arguments (unused — config via environment)
 *
 * @return  0 on success
 */
int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    const std::string brokers = env_or_default("KAFKA_BOOTSTRAP_SERVERS", "localhost:9092");
    const std::string topic   = env_or_default("KAFKA_TOPIC", "matter.commands");
    const std::string mode    = env_or_default("KAFKA_MODE", "produce");

    std::cout << "=== Matter Kafka C++ Client (librdkafka) ===\n";
    std::cout << "Bootstrap: " << brokers << "\n";
    std::cout << "Topic:     " << topic << "\n";
    std::cout << "Mode:      " << mode << "\n";

    if (mode == "produce") {
        return publish_sample_command(brokers, topic);
    }

    std::cout << "[CPP-CONSUMER] Use consumer binary for consume mode\n";
    return 0;
}
