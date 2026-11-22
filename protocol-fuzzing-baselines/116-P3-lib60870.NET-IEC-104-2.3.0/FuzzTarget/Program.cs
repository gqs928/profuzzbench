using System;
using System.IO;
using lib60870;
using lib60870.CS101;
using SharpFuzz;

internal static class Program
{
    private const int MaxAsduLength = 249;

    private static int Main(string[] args)
    {
        if (args.Length == 2 && args[0] == "--replay-file")
        {
            return ReplayFile(args[1]);
        }

        if (args.Length == 2 && args[0] == "--replay-dir")
        {
            return ReplayDirectory(args[1]);
        }

        Fuzzer.OutOfProcess.Run(stream => { _ = ParseAsdu(stream); });
        return 0;
    }

    private static int ReplayFile(string path)
    {
        try
        {
            using var stream = File.OpenRead(path);
            var decoded = ParseAsdu(stream);
            Console.WriteLine($"OK\t{Path.GetFileName(path)}\t{(decoded ? "decoded" : "rejected")}");
            return 0;
        }
        catch (Exception ex)
        {
            Console.Error.WriteLine($"FAIL\t{Path.GetFileName(path)}\t{ex.GetType().FullName}\t{ex.Message}");
            return 1;
        }
    }

    private static int ReplayDirectory(string directory)
    {
        var failed = 0;
        var total = 0;
        foreach (var path in Directory.EnumerateFiles(directory)
                     .Where(path => !string.Equals(Path.GetFileName(path), "README.txt", StringComparison.Ordinal))
                     .OrderBy(x => x, StringComparer.Ordinal))
        {
            total++;
            try
            {
                using var stream = File.OpenRead(path);
                var decoded = ParseAsdu(stream);
                Console.WriteLine($"OK\t{Path.GetFileName(path)}\t{(decoded ? "decoded" : "rejected")}");
            }
            catch (Exception ex)
            {
                failed++;
                Console.WriteLine($"FAIL\t{Path.GetFileName(path)}\t{ex.GetType().FullName}\t{ex.Message}");
            }
        }

        Console.WriteLine($"SUMMARY\ttotal={total}\tfailed={failed}");
        return failed == 0 ? 0 : 1;
    }

    private static bool ParseAsdu(Stream input)
    {
        // Read at most one byte beyond the wire limit; this keeps the harness
        // bounded even when it is called outside AFL++'s -G input-size guard.
        var bytes = new byte[MaxAsduLength + 1];
        var length = 0;
        while (length < bytes.Length)
        {
            var read = input.Read(bytes, length, bytes.Length - length);
            if (read == 0)
                break;
            length += read;
        }

        if (length > MaxAsduLength)
            return false;

        Array.Resize(ref bytes, length);
        var parameters = new ApplicationLayerParameters
        {
            SizeOfCOT = 2,
            SizeOfCA = 2,
            SizeOfIOA = 3,
            MaxAsduLength = MaxAsduLength,
        };

        try
        {
            var asdu = new ASDU(parameters, bytes, 0, bytes.Length);

            // Read all envelope fields and decode every information object so
            // coverage reaches the versioned library's type-specific parsers.
            _ = asdu.TypeId;
            _ = asdu.Cot;
            _ = asdu.Oa;
            _ = asdu.Ca;
            _ = asdu.IsTest;
            _ = asdu.IsNegative;
            _ = asdu.IsSequence;

            for (var i = 0; i < asdu.NumberOfElements; i++)
            {
                var item = asdu.GetElement(i);
                _ = item.Type;
                _ = item.ObjectAddress;
                _ = item.GetEncodedSize();
            }
            return true;
        }
        catch (ASDUParsingException)
        {
            // Malformed wire input rejected by the library's documented parser
            // exception is an ordinary fuzzing outcome, not a harness crash.
            return false;
        }
    }
}
