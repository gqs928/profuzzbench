# Build attempts

## Attempt 1 — failed before fuzzing

The source archive checksum passed, but Dockerfile extraction ran from `/opt/profile` while naming the archive as though it were in that directory's root. The archive actually lives at `/opt/profile/source/lib60870.NET-v2.3.0.tar.gz`, so the image build stopped before compiling the target or running any seed. The full log is `docker-build-attempt-01.log`. Fixed the extraction path to include `source/`; the retry is logged separately.

## Attempt 2 — failed during upstream project compilation

The path fix allowed archive verification and exact 81-seed regeneration to pass. Compilation then showed the release's `.net8/lib60870.csproj` lists source paths relative to `.net8/`, while the tagged archive stores the source files under the sibling `lib60870/` tree. The full compiler output is `docker-build-attempt-02.log`. The build now copies that pinned source tree into the project directory before compiling; the upstream source archive itself remains unchanged and hashed.

## Effective project metadata used by the campaign

The release archive ships both `.net8/lib60870.csproj` and `lib60870/lib60870.csproj`. Both list the same 64 C# source files, but the canonical `lib60870` project targets `netstandard2.0` and pins `System.IO.Ports` 6.0.0; the `.net8` variant targets `net8.0` and uses `System.IO.Ports` 8.0.0. The Docker build merges the official `lib60870/` tree into the path referenced by the harness, so the copied canonical project metadata is what actually builds. The formal run therefore tested the exact v2.3.0 parser source under a .NET 8 harness/runtime, with the library assembly targeting netstandard2.0. A source scan found no conditional-compilation directives in the library tree. This effective target and dependency choice is recorded explicitly so the project-directory name cannot be mistaken for the library target framework.
