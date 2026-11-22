Source template: Libreswan 5.4.1, testing/pluto/fuzzer-ikev2-01/ikev2-fuzzing-scanner.sh
Source archive SHA-256: 7b0f90c9a83b3ad96b430d85495074eb626599024c973789c1b0b6cff032ee10
Transformation: exact fixed IKE header fields plus deterministic random body bytes; packet length recomputed. These are malformed parser probes, not complete valid IKE SA_INIT payload sequences.
