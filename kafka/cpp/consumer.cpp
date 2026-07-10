/**
 * @file    consumer.cpp
 * @brief   Matter commands Kafka consumer (C++ / librdkafka)
 * @req     MAT-REQ-018, MAT-REQ-032
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#include <librdkafka/rdkafkacpp.h>

#include <cstdlib>
#include <iostream>
#include <string>

/**
 * @brief   Read environment variable with default fallback
 */
static std::string env_or_default(const char *key, const char *fallback)
{
    const char *val = std::getenv(key);
    return (val != nullptr && val[0] != '\0') ? std::string(val) : std::string(fallback);
}

/**
 * @brief   Consume Matter command events from Kafka
 *
 * @param[in] brokers  Bootstrap servers
 * @param[in] topic    Topic to subscribe
 * @param[in] group    Consumer group ID
 *
 * @return  0 on success
 */
static int consume_commands(const std::string &brokers,
                            const std::string &topic,
                            const std::string &group)
{
    std::string errstr;
    RdKafka::Conf *conf = RdKafka::Conf::create(RdKafka::Conf::CONF_GLOBAL);

    conf->set("bootstrap.servers", brokers, errstr);
    conf->set("group.id", group, errstr);
    conf->set("auto.offset.reset", "earliest", errstr);

    RdKafka::KafkaConsumer *consumer = RdKafka::KafkaConsumer::create(conf, errstr);
    delete conf;

    if (consumer == nullptr) {
        std::cerr << "[CPP-CONSUMER] Failed: " << errstr << "\n";
        return 1;
    }

    RdKafka::ErrorCode err = consumer->subscribe({topic});
    if (err != RdKafka::ERR_NO_ERROR) {
        std::cerr << "[CPP-CONSUMER] Subscribe failed: " << RdKafka::err2str(err) << "\n";
        delete consumer;
        return 1;
    }

    std::cout << "[CPP-CONSUMER] Listening on " << topic << " (group=" << group << ")\n";

    int idle = 0;
    while (idle < 10) {
        RdKafka::Message *msg = consumer->consume(2000);
        if (msg == nullptr) {
            ++idle;
            continue;
        }

        switch (msg->err()) {
        case RdKafka::ERR_NO_ERROR:
            idle = 0;
            std::cout << "[CPP-CONSUMER] partition=" << msg->partition()
                      << " offset=" << msg->offset()
                      << " value=" << static_cast<const char *>(msg->payload())
                      << "\n";
            break;
        case RdKafka::ERR__TIMED_OUT:
            ++idle;
            break;
        default:
            std::cerr << "[CPP-CONSUMER] Error: " << msg->errstr() << "\n";
            ++idle;
            break;
        }
        delete msg;
    }

    consumer->close();
    delete consumer;
    RdKafka::wait_destroyed(5000);
    std::cout << "[CPP-CONSUMER] Done\n";
    return 0;
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    const std::string brokers = env_or_default("KAFKA_BOOTSTRAP_SERVERS", "localhost:9092");
    const std::string topic   = env_or_default("KAFKA_TOPIC", "matter.commands");
    const std::string group   = env_or_default("KAFKA_GROUP_ID", "mtt-cpp-consumer");
    const std::string mode    = env_or_default("KAFKA_MODE", "consume");

    std::cout << "=== Matter Kafka C++ Consumer ===\n";

    if (mode == "produce") {
        std::cerr << "Use mtt_kafka_producer for produce mode\n";
        return 1;
    }

    return consume_commands(brokers, topic, group);
}
