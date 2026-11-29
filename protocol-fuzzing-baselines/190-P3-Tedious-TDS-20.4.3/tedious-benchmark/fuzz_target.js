'use strict';

const TokenStreamParser = require('./source/package/lib/token/stream-parser');
const fs = require('node:fs');
const path = require('node:path');

const parserOptions = {
  useUTC: true,
  lowerCaseGuids: false,
  tdsVersion: '7_4',
  useColumnNames: false,
  columnNameReplacer: undefined,
  camelCaseColumns: false
};

const parserFindings = new Map();
let ignoredEnvchangeWarnings = 0;
const originalConsoleError = console.error;
console.error = (...args) => {
  if (String(args[0]).startsWith('Tedious > Unsupported ENVCHANGE type ')) {
    ignoredEnvchangeWarnings++;
    return;
  }
  originalConsoleError(...args);
};

process.on('exit', () => {
  console.log(`UNEXPECTED_PARSER_FINDINGS=${JSON.stringify(Object.fromEntries(parserFindings))}`);
  console.log(`EXPECTED_UNSUPPORTED_ENVCHANGE_WARNINGS=${ignoredEnvchangeWarnings}`);
});

function isProtocolRejection(error) {
  if (!(error instanceof Error)) return false;
  const message = error.message;
  return message === 'unexpected end of data' ||
    message === 'Unknown protocol byte in routing change event' ||
    message === 'Invalid type!' ||
    message === 'unreachable' ||
    message.startsWith('Unknown type: ') ||
    message.startsWith('Malformed ') ||
    message.startsWith('Unrecognised data type 0x') ||
    message.startsWith('Unrecognised type ') ||
    message.startsWith('Unsupported dataLength ') ||
    message.startsWith('Unsupported numeric dataLength ') ||
    message.startsWith('Unsupported guid size ') ||
    message.startsWith('Partially Length-prefixed Bytes unmatched lengths :') ||
    message.startsWith('Server sent an invalid packet size:');
}

function captureParserFinding(error, data) {
  if (!(error instanceof Error) || typeof error.stack !== 'string') {
    return false;
  }
  const match = error.stack.match(/source\/package\/src\/(?:token\/)?([^:\n]+\.ts):(\d+):\d+/);
  if (!match) {
    return false;
  }

  const key = `${error.name}:${match[1]}:${match[2]}`;
  const prior = parserFindings.get(key);
  parserFindings.set(key, (prior?.count || 0) + 1);
  if (!prior) {
    const file = `${error.name}-${match[1]}-${match[2]}.bin`;
    fs.writeFileSync(path.join(__dirname, 'results', 'findings', file), data);
  }
  return true;
}

function fuzz(data) {
  const parser = new TokenStreamParser(parserOptions);
  try {
    for (let offset = 0; offset < data.length;) {
      const width = Math.min(data.length - offset, 1 + (offset % 8));
      parser.write(data.subarray(offset, offset + width));
      while (parser.read() !== undefined) {}
      offset += width;
    }
    parser.end();
  } catch (error) {
    if (!isProtocolRejection(error)) {
      if (captureParserFinding(error, data)) return;
      throw error;
    }
  }
}

module.exports = { fuzz };
