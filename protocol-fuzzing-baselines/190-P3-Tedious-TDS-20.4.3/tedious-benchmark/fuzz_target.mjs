import { createRequire } from 'node:module';
const require = createRequire(import.meta.url);
const StreamParser = require('./node_modules/tedious/lib/token/stream-parser');
const parserOptions = {
  useUTC: true,
  lowerCaseGuids: false,
  tdsVersion: '7_4',
  useColumnNames: false,
  columnNameReplacer: undefined,
  camelCaseColumns: false,
};
export function fuzz(data) {
  if (data.length > 4096) return;
  const parser = new StreamParser(parserOptions);
  parser.write(Buffer.from(data));
  while (parser.read() !== undefined) {}
  parser.end();
}
