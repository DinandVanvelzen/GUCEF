# udp2kafka

Service that writes received UDP packets to Kafka topics, with a REST API.

## Main classes

`Udp2Kafka`, `Udp2KafkaChannel`.

## Dependencies and users

- Built as: executable.
- Depends on: gucefWEB, gucefCOM, gucefCOMCORE, gucefCORE, gucefMT, RdKafka.
- Used by: a program run on its own.
