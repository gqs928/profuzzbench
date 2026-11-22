#!/usr/bin/env python3
"""Coverage-guided fuzzing of websockets 17.4's RFC 6455 frame parser."""
import sys

import atheris

with atheris.instrument_imports():
    from websockets.exceptions import PayloadTooBig, ProtocolError
    from websockets.frames import CLOSE, Frame


@atheris.instrument_func
def TestOneInput(data: bytes) -> None:
    if len(data) > 1 << 20:
        return
    offset = 0
    frame_count = 0

    def read_exact(length: int):
        nonlocal offset
        if length > len(data) - offset:
            raise EOFError
        result = data[offset : offset + length]
        offset += length
        if False:
            yield None
        return result

    while offset < len(data) and frame_count < 64:
        parser = Frame.parse(read_exact, mask=True, max_size=1 << 20)
        try:
            next(parser)
        except StopIteration as completed:
            frame = completed.value
            frame_count += 1
            if frame.opcode is CLOSE:
                try:
                    frame.check()
                except ProtocolError:
                    pass
        except (EOFError, PayloadTooBig, ProtocolError):
            break


def main() -> None:
    atheris.Setup(sys.argv, TestOneInput)
    atheris.Fuzz()


if __name__ == "__main__":
    main()
