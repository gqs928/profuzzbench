#include "rdkafka.h"
#include "rdkafka_mock.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

static int set_conf(rd_kafka_conf_t *conf, const char *key, const char *value)
{
	char errstr[256];
	return rd_kafka_conf_set(conf, key, value, errstr, sizeof(errstr)) == RD_KAFKA_CONF_OK;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	static const char topic[] = "baseline_topic";
	rd_kafka_conf_t *owner_conf = rd_kafka_conf_new();
	rd_kafka_conf_t *client_conf = NULL;
	rd_kafka_t *owner = NULL;
	rd_kafka_t *client = NULL;
	rd_kafka_mock_cluster_t *cluster = NULL;
	rd_kafka_topic_t *topic_handle = NULL;
	const char *brokers;
	char errstr[256];
	int mode;

	if (size > 1024)
		size = 1024;
	if (!owner_conf)
		return 0;
	if (!set_conf(owner_conf, "client.id", "mock-owner") ||
	    !set_conf(owner_conf, "log_level", "0"))
		goto done;
	owner = rd_kafka_new(RD_KAFKA_PRODUCER, owner_conf, errstr, sizeof(errstr));
	owner_conf = NULL;
	if (!owner)
		goto done;
	cluster = rd_kafka_mock_cluster_new(owner, 1);
	if (!cluster)
		goto done;
	if (rd_kafka_mock_topic_create(cluster, topic, 1, 1) != RD_KAFKA_RESP_ERR_NO_ERROR)
		goto done;
	brokers = rd_kafka_mock_cluster_bootstraps(cluster);
	if (!brokers)
		goto done;
	client_conf = rd_kafka_conf_new();
	if (!client_conf || !set_conf(client_conf, "bootstrap.servers", brokers) ||
	    !set_conf(client_conf, "client.id", "fuzz-client") ||
	    !set_conf(client_conf, "log_level", "0") ||
	    !set_conf(client_conf, "message.timeout.ms", "100") ||
	    !set_conf(client_conf, "request.timeout.ms", "100") ||
	    !set_conf(client_conf, "socket.timeout.ms", "100") ||
	    !set_conf(client_conf, "retries", "0"))
		goto done;
	mode = size ? data[0] & 1 : 0;
	if (mode) {
		if (!set_conf(client_conf, "group.id", "baseline-group") ||
		    !set_conf(client_conf, "auto.offset.reset", "earliest"))
			goto done;
	}
	client = rd_kafka_new(mode ? RD_KAFKA_CONSUMER : RD_KAFKA_PRODUCER,
			      client_conf, errstr, sizeof(errstr));
	client_conf = NULL;
	if (!client)
		goto done;

	if (mode) {
		rd_kafka_topic_partition_list_t *topics =
			rd_kafka_topic_partition_list_new(1);
		rd_kafka_topic_partition_list_add(topics, topic, RD_KAFKA_PARTITION_UA);
		(void)rd_kafka_subscribe(client, topics);
		rd_kafka_topic_partition_list_destroy(topics);
		for (int i = 0; i < 5; i++) {
			rd_kafka_message_t *message = rd_kafka_consumer_poll(client, 20);
			if (message)
				rd_kafka_message_destroy(message);
		}
		(void)rd_kafka_consumer_close(client);
	} else {
		topic_handle = rd_kafka_topic_new(client, topic, NULL);
		if (topic_handle) {
			(void)rd_kafka_produce(topic_handle, RD_KAFKA_PARTITION_UA,
					       RD_KAFKA_MSG_F_COPY, (void *)data, size,
					       NULL, 0, NULL);
			(void)rd_kafka_flush(client, 200);
		}
	}

done:
	if (topic_handle)
		rd_kafka_topic_destroy(topic_handle);
	if (client)
		rd_kafka_destroy(client);
	if (client_conf)
		rd_kafka_conf_destroy(client_conf);
	if (cluster)
		rd_kafka_mock_cluster_destroy(cluster);
	if (owner)
		rd_kafka_destroy(owner);
	if (owner_conf)
		rd_kafka_conf_destroy(owner_conf);
	return 0;
}
