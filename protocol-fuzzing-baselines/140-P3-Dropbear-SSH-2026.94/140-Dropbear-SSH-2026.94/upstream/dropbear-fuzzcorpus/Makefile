FUZZ_TARGETS=fuzzer-preauth fuzzer-pubkey fuzzer-verify fuzzer-preauth_nomaths \
	fuzzer-kexdh fuzzer-kexecdh fuzzer-kexcurve25519 fuzzer-client fuzzer-client_nomaths \
	fuzzer-postauth_nomaths fuzzer-cliconf \
	fuzzer-kexsntrup-srv fuzzer-kexsntrup-cli \
	fuzzer-kexmlkem-srv fuzzer-kexmlkem-cli

CORPUSES = $(addsuffix _seed_corpus.zip, $(FUZZ_TARGETS))

all: $(CORPUSES)

%_seed_corpus.zip: %/* Makefile
	-rm $@
	cd $*; zip ../$@ *

list-fuzz-targets:
	@echo $(FUZZ_TARGETS)

