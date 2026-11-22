#!/usr/bin/env node
import process from "node:process";
import { OPCUAServer, DataType, MessageSecurityMode, SecurityPolicy, StatusCodes, Variant } from "node-opcua";

const PORT = 4841;
const NAMESPACE_URI = "urn:codex:node-opcua:benchmark";
const server = new OPCUAServer({
  host: "127.0.0.1",
  hostname: "127.0.0.1",
  port: PORT,
  resourcePath: "/UA/Benchmark",
  securityModes: [MessageSecurityMode.None],
  securityPolicies: [SecurityPolicy.None],
  allowAnonymous: true,
  applicationUri: "urn:codex:node-opcua:benchmark-server",
});

let stopping = false;
async function shutdown() {
  if (stopping) return;
  stopping = true;
  try { await server.shutdown(); } catch (error) { console.error(error); }
  process.exit(0);
}
process.once("SIGTERM", shutdown);
process.once("SIGINT", shutdown);

await server.initialize();
const addressSpace = server.engine.addressSpace;
if (!addressSpace) throw new Error("server address space is not initialized");
const namespace = addressSpace.registerNamespace(NAMESPACE_URI);
const object = namespace.addObject({
  nodeId: `ns=${namespace.index};s=BenchmarkObject`,
  browseName: "BenchmarkObject",
  organizedBy: addressSpace.rootFolder.objects,
});
let value = 42;
namespace.addVariable({
  nodeId: `ns=${namespace.index};s=BenchmarkValue`,
  browseName: "BenchmarkValue",
  componentOf: object,
  dataType: DataType.Int32,
  accessLevel: "CurrentRead | CurrentWrite",
  userAccessLevel: "CurrentRead | CurrentWrite",
  value: {
    get: () => new Variant({ dataType: DataType.Int32, value }),
    set: (next) => { value = Number(next.value); return StatusCodes.Good; },
  },
});
await server.start();
console.log(`node-opcua=2.187.3 endpoint=opc.tcp://127.0.0.1:${PORT}/UA/Benchmark namespace=${namespace.index}`);
