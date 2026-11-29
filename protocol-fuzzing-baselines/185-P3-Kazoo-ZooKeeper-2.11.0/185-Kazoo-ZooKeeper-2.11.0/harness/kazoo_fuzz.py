import atheris
import sys

with atheris.instrument_imports():
    from kazoo.protocol import serialization as s


EXPECTED_REJECTIONS = (IndexError, UnicodeDecodeError, ValueError, TypeError, s.struct.error)
DECODERS = (
    s.read_string,
    s.read_buffer,
    s.read_acl,
    s.Connect.deserialize,
    s.Watch.deserialize,
    s.ReplyHeader.deserialize,
    lambda data, offset: s.stat_struct.unpack_from(data, offset),
    s.GetChildren.deserialize,
    s.GetChildren2.deserialize,
    s.GetData.deserialize,
    s.Exists.deserialize,
    s.SetData.deserialize,
    s.Create.deserialize,
    s.Delete.deserialize,
    s.MultiHeader.deserialize,
    s.SASL.deserialize,
)


def TestOneInput(data):
    for decoder in DECODERS:
        try:
            decoder(data, 0)
        except EXPECTED_REJECTIONS:
            pass


atheris.Setup(sys.argv, TestOneInput)
atheris.Fuzz()
