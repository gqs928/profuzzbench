# Failed Libreswan image build attempt 2

- Date: 2026-11-15 UTC.
- The build stopped during `apt-get update`; the container's default Docker network could not consistently reach the Ubuntu archive at `archive.ubuntu.com:80` (gateway address `198.18.0.56`). The package index was incomplete, so `apt-get install` reported missing candidates. No protocol harness or campaign ran.
- A host-side check confirmed the official Ubuntu archive responds over both HTTP and HTTPS. The successful retry used Docker host networking; the source build configuration remained `INITSYSTEM=`.
