'use strict';

const fs = require('node:fs');
const TokenStreamParser = require('./source/package/lib/token/stream-parser');

const file = process.argv[2];
if (!file) throw new Error('usage: node replay_one.js INPUT');

const parser = new TokenStreamParser({
  useUTC: true,
  lowerCaseGuids: false,
  tdsVersion: '7_4',
  useColumnNames: false,
  columnNameReplacer: undefined,
  camelCaseColumns: false
});

try {
  parser.write(fs.readFileSync(file));
  while (parser.read() !== undefined) {}
  parser.end();
  process.exitCode = 1;
  console.log(JSON.stringify({ status: 'not-reproduced', file }));
} catch (error) {
  if (!error.stack?.includes('/source/package/src/') && !error.stack?.includes('/source/package/lib/')) throw error;
  console.log(JSON.stringify({ status: 'reproduced', file, name: error.name, message: error.message }));
}
