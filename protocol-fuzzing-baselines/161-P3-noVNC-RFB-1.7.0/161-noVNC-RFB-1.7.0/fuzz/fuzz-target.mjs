import { JSDOM } from "jsdom";

const dom = new JSDOM("<!doctype html><html><body></body></html>");
globalThis.window = dom.window;
globalThis.document = dom.window.document;
globalThis.MutationObserver = dom.window.MutationObserver;
globalThis.CustomEvent = dom.window.CustomEvent;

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

export function fuzz(data) {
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
