#!/usr/bin/env node
import fs from "node:fs";
import net from "node:net";
import process from "node:process";
import { setTimeout as delay } from "node:timers/promises";
import { AttributeIds, DataType, MessageSecurityMode, OPCUAClient, SecurityPolicy, StatusCodes } from "node-opcua";

const PORT = Number(process.env.OPCUA_PORT || 4841);
const NAMESPACE_URI = "urn:codex:node-opcua:benchmark";
const ROOT = new URL(".", import.meta.url).pathname;
function fixture(name) {
  let data = fs.readFileSync(`${ROOT}seeds/source-corpus/${name}`);
  if (data.length >= 8 && data.readUInt32LE(4) === data.length - 4) data = data.subarray(0, -4);
  return data;
}
async function receiveFrame(socket) {
  let frame = Buffer.alloc(0);
  while (frame.length < 8) {
    const part = await new Promise((resolve, reject) => {
      const timer = setTimeout(() => reject(new Error("timeout waiting for UACP header")), 5000);
      socket.once("data", (d) => { clearTimeout(timer); resolve(d); });
      socket.once("error", (e) => { clearTimeout(timer); reject(e); });
      socket.once("end", () => { clearTimeout(timer); reject(new Error("EOF in UACP header")); });
    });
    frame = Buffer.concat([frame, part]);
  }
  const size = frame.readUInt32LE(4);
  if (size < 8 || size > 16 * 1024 * 1024) throw new Error(`invalid UACP frame size ${size}`);
  while (frame.length < size) {
    const part = await new Promise((resolve, reject) => {
      const timer = setTimeout(() => reject(new Error("timeout waiting for UACP body")), 5000);
      socket.once("data", (d) => { clearTimeout(timer); resolve(d); });
      socket.once("error", (e) => { clearTimeout(timer); reject(e); });
      socket.once("end", () => { clearTimeout(timer); reject(new Error(`EOF in UACP frame ${frame.length}/${size}`)); });
    });
    frame = Buffer.concat([frame, part]);
  }
  return frame.subarray(0, size);
}
async function rawHandshake() {
  const socket = net.createConnection({ host: "127.0.0.1", port: PORT });
  socket.setTimeout(5000);
  await new Promise((resolve, reject) => { socket.once("connect", resolve); socket.once("error", reject); });
  socket.write(fixture("hel.bin"));
  const ack = await receiveFrame(socket);
  if (ack.toString("ascii", 0, 4) !== "ACKF") throw new Error(`expected ACKF, got ${ack.subarray(0,4).toString("ascii")}`);
  socket.write(fixture("opn.bin"));
  const opn = await receiveFrame(socket);
  if (opn.toString("ascii", 0, 4) !== "OPNF") throw new Error(`expected OPNF, got ${opn.subarray(0,4).toString("ascii")}`);
  const channelId = opn.readUInt32LE(8);
  // The source-corpus fixture starts with ChannelId=1/TokenId=1; node-opcua replies with ChannelId=2/TokenId=1.
  const request = fixture("msg_GetEndpointsRequest.bin");
  if (request.readUInt32LE(8) !== 1 || request.readUInt32LE(12) !== 1) throw new Error("upstream GetEndpoints fixture changed its expected source ChannelId/TokenId");
  const payload = Buffer.from(request);
  payload.writeUInt32LE(channelId, 8);
  if (channelId !== 2) throw new Error(`pinned node-opcua channel id changed: expected 2, received ${channelId}`);
  socket.write(payload);
  const msg = await receiveFrame(socket);
  if (!["MSGF", "ERRF"].includes(msg.toString("ascii", 0, 4))) throw new Error(`unexpected GetEndpoints response ${msg.subarray(0,4).toString("ascii")}`);
  socket.end();
  return { helloAck: ack.subarray(0,8).toString("hex"), openSecureChannel: opn.subarray(0,8).toString("hex"), channelId, tokenId: 1, getEndpoints: msg.subarray(0,8).toString("hex"), responseBytes: msg.length };
}
async function realSession() {
  const endpoint = `opc.tcp://127.0.0.1:${PORT}/UA/Benchmark`;
  const client = OPCUAClient.create({ securityMode: MessageSecurityMode.None, securityPolicy: SecurityPolicy.None });
  await client.connect(endpoint);
  let session;
  try {
    session = await client.createSession();
    await session.readNamespaceArray();
    const namespaceIndex = session.getNamespaceIndex(NAMESPACE_URI);
    if (namespaceIndex < 0) throw new Error(`namespace ${NAMESPACE_URI} was not advertised`);
    const nodeId = `ns=${namespaceIndex};s=BenchmarkValue`;
    const before = await session.read({ nodeId, attributeId: AttributeIds.Value });
    const writeStatus = await session.write({ nodeId, attributeId: AttributeIds.Value, value: { value: { dataType: DataType.Int32, value: 43 } } });
    if (writeStatus.value !== StatusCodes.Good.value) throw new Error(`write returned ${writeStatus.toString()}`);
    const after = await session.read({ nodeId, attributeId: AttributeIds.Value });
    if (before.value.value !== 42 || after.value.value !== 43) throw new Error(`expected 42->43, got ${before.value.value}->${after.value.value}`);
    return { endpoint, namespaceIndex, nodeId, initialValue: before.value.value, writtenValue: after.value.value, status: "pass" };
  } finally {
    if (session) await session.close();
    await client.disconnect();
  }
}
async function main() {
  const started = process.hrtime.bigint();
  let report;
  try {
    const raw = await rawHandshake();
    const client = await realSession();
    report = { implementation: "node-opcua 2.187.3", protocol: "OPC UA Binary over TCP", securityPolicy: "None", status: "pass", rawTransport: raw, sessionReadWrite: client };
  } catch (error) {
    report = { implementation: "node-opcua 2.187.3", protocol: "OPC UA Binary over TCP", status: "failed", error: `${error.name}: ${error.message}` };
  }
  report.elapsedSeconds = Number(process.hrtime.bigint() - started) / 1e9;
  const output = process.argv.indexOf("--report");
  if (output >= 0 && process.argv[output + 1]) fs.writeFileSync(process.argv[output + 1], JSON.stringify(report, null, 2) + "\n");
  console.log(JSON.stringify(report, null, 2));
  if (report.status !== "pass") process.exitCode = 1;
}
await main();
