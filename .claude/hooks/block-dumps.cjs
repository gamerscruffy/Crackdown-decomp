// PreToolUse(Bash): reject recursive grep and chained file/disassembly dumps.
// Fails open: any parse problem allows the command.
function check(command) {
  // Drop heredoc bodies and quoted strings so their text is not read as commands.
  const s = command
    .replace(/<<-?\s*(['"]?)(\w+)\1([^\n]*)\n[\s\S]*?\n\s*\2(?=\n|$)/g, '$3')
    .replace(/'[^']*'|"(?:\\.|[^"\\])*"/g, 'Q');

  if (/(^|[;&|\n(]|\bdo\b)\s*(grep\s+(-\w*\s+)*(-\w*[rR]\w*|--recursive)\b|rg\s)/.test(s))
    return 'No recursive grep/rg. Use: python -I tools/tsearch.py grep "<literal>" --in <dir>/ (or grep on named files).';

  const dump = /^\s*(?:do\s+|then\s+)?(?:cat(?!\s*>)\s|sed\s+-n\s|(?:head|tail)\s+(?:-n\s*)?-?\d*\s*[^\s|<>-]|(?:python3?\s+(?:-I\s+)?)?tools\/(?:dis|fn)\.py\s(?!.*--no-code))/;
  // Statements only: a head/sed after a pipe is a filter, not a dump.
  const statements = s.split(/;|&&|\|\||\n/).map((p) => p.split('|')[0]).filter((p) => !/>\s*[\w$./~Q-]+/.test(p));
  const dumps = statements.filter((p) => dump.test(p)).length;
  const loop = /\bfor\b[\s\S]*\bdo\b/.test(s) && statements.some((p) => dump.test(p));
  if (dumps > 1 || loop)
    return 'One dump per call (cat / sed -n / head / dis.py / fn.py). Split into separate parallel Bash calls in one turn (~80 lines each); do not loop over files or addresses.';
  return null;
}

let input = '';
process.stdin.on('data', (d) => (input += d));
process.stdin.on('end', () => {
  let reason = null;
  try { reason = check(JSON.parse(input).tool_input.command || ''); } catch { return; }
  if (reason) { process.stderr.write(reason); process.exitCode = 2; }
});
