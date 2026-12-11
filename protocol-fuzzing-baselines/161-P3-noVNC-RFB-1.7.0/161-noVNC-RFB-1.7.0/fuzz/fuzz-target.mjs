import { JSDOM } from "jsdom";
import WebSocket, { WebSocketServer } from "ws";
import { once } from "node:events";
import { createHash, randomUUID } from "node:crypto";
import { mkdirSync, writeFileSync } from "node:fs";

const dom = new JSDOM("<!doctype html><html><body></body></html>");
Object.defineProperty(dom.window, "isSecureContext", { value: true, configurable: true });
globalThis.window = dom.window;
globalThis.document = dom.window.document;
globalThis.MutationObserver = dom.window.MutationObserver;
globalThis.CustomEvent = dom.window.CustomEvent;
globalThis.WebSocket = WebSocket;
Object.defineProperty(globalThis, "navigator", { value: dom.window.navigator, configurable: true });
globalThis.ResizeObserver = class { observe() {} disconnect() {} };
const originalCreateElement = document.createElement.bind(document);
document.createElement = (name, options) => {
    const element = originalCreateElement(name, options);
    if (name.toLowerCase() === "canvas") {
        const context = new Proxy({
            createImageData: (width, height) => ({ data: new Uint8ClampedArray(width * height * 4), width, height }),
            getImageData: (x, y, width, height) => ({ data: new Uint8ClampedArray(width * height * 4), width, height }),
            measureText: () => ({ width: 0 }),
        }, { get: (target, key) => key in target ? target[key] : () => {} });
        element.getContext = () => context;
    }
    return element;
};

const [{ default: RFB }, { default: Websock }, { default: RawDecoder },
    { default: CopyRectDecoder }, { default: RREDecoder },
    { default: HextileDecoder }, { default: ZlibDecoder },
    { default: TightDecoder }, { default: TightPNGDecoder },
    { default: ZRLEDecoder }, { default: JPEGDecoder },
    { default: H264Decoder }] = await Promise.all([
    import("../source/noVNC/core/rfb.js"),
    import("../source/noVNC/core/websock.js"),
    import("../source/noVNC/core/decoders/raw.js"),
    import("../source/noVNC/core/decoders/copyrect.js"),
    import("../source/noVNC/core/decoders/rre.js"),
    import("../source/noVNC/core/decoders/hextile.js"),
    import("../source/noVNC/core/decoders/zlib.js"),
    import("../source/noVNC/core/decoders/tight.js"),
    import("../source/noVNC/core/decoders/tightpng.js"),
    import("../source/noVNC/core/decoders/zrle.js"),
    import("../source/noVNC/core/decoders/jpeg.js"),
    import("../source/noVNC/core/decoders/h264.js"),
]);

const decoderTypes = [RawDecoder, CopyRectDecoder, RREDecoder, HextileDecoder,
    ZlibDecoder, TightDecoder, TightPNGDecoder, ZRLEDecoder, JPEGDecoder,
    H264Decoder];

export function parserFuzz(data) {
    if (data.length > 65536) return;
    const client = Object.create(RFB.prototype);
    const sock = new Websock();
    sock.init();
    const bytes = new Uint8Array(data);
    sock._recvMessage({ data: bytes.buffer.slice(bytes.byteOffset, bytes.byteOffset + bytes.byteLength) });
    client._sock = sock;
    client._rfbConnectionState = "connected";
    client._FBU = { rects: 0, x: 0, y: 0, width: 0, height: 0, encoding: null };
    client._decoders = decoderTypes.map((Decoder) => new Decoder());
    client._display = {
        pending: () => false,
        flush: async () => {},
        blitImage() {},
        fillRect() {},
        resize() {},
        flip() {},
    };
    client._fbWidth = 64;
    client._fbHeight = 64;
    client._fbDepth = 24;
    client._viewOnly = true;
    client._enabledContinuousUpdates = false;
    client._supportsContinuousUpdates = false;
    client._supportsFence = false;
    client._clipboardServerCapabilitiesFormats = {};
    client._capabilities = {};
    client.dispatchEvent = () => {};
    client._fail = () => false;
    client._resize = () => {};
    client._updateClip = () => {};
    client._updateScale = () => {};
    client._saveExpectedClientSize = () => {};
    client._refreshCursor = () => {};
    client._requestRemoteResize = () => {};
    client._updateContinuousUpdates = () => {};
    client._flushing = false;

    client._handleMessage();
}

// Direct-drive target: a real WebSocket carries an RFB 3.8 handshake and
// server messages into the noVNC client before each input is dispatched.
const directServer = new WebSocketServer({ host: "127.0.0.1", port: 0 });
await once(directServer, "listening");
directServer._server.unref();
const directPort = directServer.address().port;
let directConnections = 0;
let directRfbMessages = 0;
let directInputs = 0;
let directHandlerCalls = 0;
let directTargetExceptions = 0;
let pendingInput = null;
let activeFuzzInput = null;
const directFindingHashes = new Set();
const directFindingsDir = process.env.DIRECT_FINDINGS_DIR;
const directStatsDir = process.env.DIRECT_STATS_DIR;
const productionHandleMessage = RFB.prototype._handleMessage;
RFB.prototype._handleMessage = function (...args) {
    directHandlerCalls++;
    try {
        return productionHandleMessage.apply(this, args);
    } catch (error) {
        if (!activeFuzzInput) throw error;
        directTargetExceptions++;
        const digest = createHash("sha256").update(activeFuzzInput).digest("hex");
        if (!directFindingHashes.has(digest)) {
            directFindingHashes.add(digest);
            if (directFindingsDir) {
                mkdirSync(directFindingsDir, { recursive: true });
                writeFileSync(`${directFindingsDir}/exception-${digest}.bin`, activeFuzzInput);
                writeFileSync(`${directFindingsDir}/exception-${digest}.txt`, `${error?.stack || error}\n`);
            }
            console.error(`DIRECT_TARGET_EXCEPTION sha256=${digest} message=${error?.message || error}`);
            console.error(error?.stack || error);
        }
        try { this._sock.close(); } catch {}
    }
};

directServer.on("connection", (socket) => {
    directConnections++;
    socket.send(Buffer.from("RFB 003.008\n"));
    let stage = 0;
    socket.on("message", () => {
        if (stage === 0) socket.send(Buffer.from([1, 1])); // None security type
        else if (stage === 1) socket.send(Buffer.from([0, 0, 0, 0])); // SecurityResult OK
        else if (stage === 2) socket.send(Buffer.from([
            0, 1, 0, 1, // framebuffer 1x1
            32, 24, 0, 1, // pixel format
            0, 255, 0, 255, 0, 255, // channel maxima
            16, 8, 0, 0, 0, 0, // shifts and padding
            0, 0, 0, 0, 0, // name length
        ]));
        else if (pendingInput && pendingInput.length) {
            directRfbMessages++;
            socket.send(pendingInput);
            pendingInput = null;
        }
        stage++;
    });
});

export async function fuzz(data) {
    if (data.length > 65536) return;
    directInputs++;
    activeFuzzInput = Buffer.from(data);
    const target = document.createElement("div");
    const client = new RFB(target, `ws://127.0.0.1:${directPort}`);
    pendingInput = Buffer.from(data);
    try { await new Promise((resolve, reject) => {
        const timer = setTimeout(() => { client.disconnect(); reject(new Error("RFB direct-driver timeout")); }, 2000);
        client.addEventListener("connect", () => {
            // Force noVNC's own Websock receive callback over the real wire.
            setTimeout(() => {
                clearTimeout(timer);
                client.disconnect();
                client._sock.close();
                resolve();
            }, 20);
        }, { once: true });
        client.addEventListener("disconnect", () => {
            if (pendingInput) { clearTimeout(timer); reject(new Error("RFB session ended before fuzz input delivery")); }
        }, { once: true });
    }); } finally { activeFuzzInput = null; }
}

process.on("exit", () => {
    directServer.close();
    console.log(`direct_rfb_stats connections=${directConnections} inputs=${directInputs} server_messages=${directRfbMessages} handler_calls=${directHandlerCalls} target_exceptions=${directTargetExceptions} unique_exception_inputs=${directFindingHashes.size}`);
    if (directStatsDir && directInputs > 0) {
        mkdirSync(directStatsDir, { recursive: true });
        writeFileSync(`${directStatsDir}/stats-${process.pid}-${randomUUID()}.tsv`,
            `${directConnections}\t${directInputs}\t${directRfbMessages}\t${directHandlerCalls}\t${directTargetExceptions}\t${directFindingHashes.size}\n`);
    }
    if (directInputs > 0 && (directConnections === 0 || directRfbMessages === 0 || directHandlerCalls === 0)) process.exitCode = 1;
});
