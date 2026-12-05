import argparse
from collections import Counter
from datetime import datetime, timezone
from functools import lru_cache
from pathlib import Path
import re
from tempfile import TemporaryDirectory
import subprocess as sp, shutil, json, hashlib, sys, random
from concurrent.futures import ThreadPoolExecutor
ROOT=Path(__file__).resolve().parents[1];cases={}
def case(y,d,p,t,a,*args):cases.setdefault((y,d,p),[]).append((t,str(a),list(args)))
def both(y,d,t,a,b):case(y,d,1,t,a);case(y,d,2,t,b)
both(2015,1,'()())',-1,5);both(2015,2,'2x3x4\n1x1x10',101,48);both(2015,3,'^v^v^v^v^v',2,11)
both(2016,1,'R8, R4, R4, R8',8,4);both(2017,1,'1212',0,6);both(2018,1,'+1\n-2\n+3\n+1',3,2);both(2019,1,'12\n14\n1969\n100756',34241,51316)
both(2020,1,'1721\n979\n366\n299\n675\n1456',514579,241861950);case(2020,1,1,'1010\n1000\n1020',1020000)
both(2020,2,'1-3 a: abcde\n1-3 b: cdefg\n2-9 c: ccccccccc',2,1)
both(2020,3,'..##.......\n#...#...#..\n.#....#..#.\n..#.#...#.#\n.#...##..#.\n..#.##.....\n.#.#.#....#\n.#........#\n#.##...#...\n#...##....#\n.#..#...#.#',7,336)
both(2020,4,'ecl:gry pid:860033327 eyr:2020 hcl:#fffffd byr:1937 iyr:2017 hgt:183cm\n\necl:gry pid:860033327 eyr:2020 hcl:#fffffd byr:1900 iyr:2017 hgt:183cm\n\necl:gry',2,1)
case(2020,5,1,'BFFFBBFRRR\nFFFBBBFRRR\nBBFFBBFRLL',820)
def seat(n):return ''.join(('B' if b=='1' else 'F') if i<7 else ('R' if b=='1' else 'L') for i,b in enumerate(f'{n:010b}'))
case(2020,5,2,'\n'.join(map(seat,[100,101,103,104])),102)
both(2020,6,'abc\n\na\nb\nc\n\nab\nac\n\na\na\na\na\n\nb',11,6)
both(2020,7,'bright white bags contain 1 shiny gold bag.\nshiny gold bags contain 2 faded blue bags.\nfaded blue bags contain no other bags.',1,2)
both(2020,8,'nop +0\nacc +1\njmp +4\nacc +3\njmp -3\nacc -99\nacc +1\njmp -4\nacc +6',5,8)
x='35\n20\n15\n25\n47\n40\n62\n55\n65\n95\n102\n117\n150\n182\n127\n219\n299\n277\n309\n576';case(2020,9,1,x,127,'--preamble','5');case(2020,9,2,x,62,'--preamble','5')
both(2020,10,'16\n10\n15\n5\n1\n11\n7\n19\n6\n12\n4',35,8)
both(2020,11,'L.LL.LL.LL\nLLLLLLL.LL\nL.L.L..L..\nLLLL.LL.LL\nL.LL.LL.LL\nL.LLLLL.LL\n..L.L.....\nLLLLLLLLLL\nL.LLLLLL.L\nL.LLLLL.LL',37,26)
both(2020,12,'F10\nN3\nF7\nR90\nF11',25,286);both(2020,13,'939\n7,13,x,x,59,x,31,19',295,1068781)
case(2020,14,1,'mask = XXXXXXXXXXXXXXXXXXXXXXXXXXXXX1XXXX0X\nmem[8] = 11\nmem[7] = 101\nmem[8] = 0',165);case(2020,14,2,'mask = 000000000000000000000000000000X1001X\nmem[42] = 100\nmask = 00000000000000000000000000000000X0XX\nmem[26] = 1',208)
both(2020,15,'0,3,6',436,175594);case(2020,15,1,'1,3,2',1)
case(2020,16,1,'class: 1-3 or 5-7\nrow: 6-11 or 33-44\nseat: 13-40 or 45-50\n\nyour ticket:\n7,1,14\n\nnearby tickets:\n7,3,47\n40,4,50\n55,2,20\n38,6,12',71)
case(2020,16,2,'class: 0-1 or 4-19\ndeparture row: 0-5 or 8-19\nseat: 0-13 or 16-19\n\nyour ticket:\n11,12,13\n\nnearby tickets:\n3,9,18\n15,1,5\n5,14,9',11)
both(2020,17,'.#.\n..#\n###',112,848);both(2020,18,'1 + 2 * 3 + 4 * 5 + 6',71,231)
both(2020,19,'0: 8 11\n8: 42\n11: 42 31\n42: "a"\n31: "b"\n\naab\naaab\naaabb\nab\naabb',1,3)
# Custom 2x2 tile assembly. Use 9x9 interiors? 20x20 image could contain monsters by chance; use 8x8 interiors (16x16 image).
rng=random.Random(99);n=10;g=[[rng.choice('.#') for x in range(2*n-1)] for y in range(2*n-1)];blocks=[];inside=0
for i,(y,x) in enumerate([(0,0),(0,n-1),(n-1,0),(n-1,n-1)],2):
 t=[''.join(row[x:x+n]) for row in g[y:y+n]];inside+=sum(r[1:-1].count('#') for r in t[1:-1]);blocks.append(f'Tile {i}:\n'+'\n'.join(t))
both(2020,20,'\n\n'.join(blocks),120,inside)
both(2020,21,'mxmxvkd kfcds sqjhc nhms (contains dairy, fish)\ntrh fvjkl sbzzf mxmxvkd (contains dairy)\nsqjhc fvjkl (contains soy)\nsqjhc mxmxvkd sbzzf (contains fish)',5,'mxmxvkd,sqjhc,fvjkl')
both(2020,22,'Player 1:\n9\n2\n6\n3\n1\n\nPlayer 2:\n5\n8\n4\n7\n10',306,291);both(2020,23,'389125467','67384529',149245887792);both(2020,24,'e',1,0);case(2020,25,1,'5764801\n17807724',14897079)
both(2021,1,'199\n200\n208\n210\n200\n207\n240\n269\n260\n263',7,5);both(2021,2,'forward 5\ndown 5\nforward 8\nup 3\ndown 8\nforward 2',150,900)
both(2022,1,'1000\n2000\n3000\n\n4000\n\n5000\n6000\n\n7000\n8000\n9000\n\n10000',24000,45000);both(2022,2,'A Y\nB X\nC Z',15,12)
case(2023,1,1,'1abc2\npqr3stu8vwx\na1b2c3d4e5f\ntreb7uchet',142);case(2023,1,2,'two1nine\neightwothree\nabcone2threexyz\nxtwone3four\n4nineeightseven2\nzoneight234\n7pqrstsixteen',281)
both(2024,1,'3   4\n4   3\n2   5\n1   3\n3   9\n3   3',11,31)
nums='\n'.join(str(i) for i in range(1,7) for _ in range(i));both(2026,1,nums,120,6);both(2026,2,'obbvb',16,25);case(2026,3,1,'#####\n'*5,30);case(2026,3,2,'.#.\n#.#\n.#.',1);case(2026,4,1,'abcabc\nxyxy\naaaa',6);case(2026,4,2,'abc\nabc',3)
both(2016,2,'ULL\nRRDDD\nLURDL\nUUUUD','1985','5DB3')
both(2016,3,'101 301 501\n102 302 502\n103 303 503\n201 401 601\n202 402 602\n203 403 603',3,6)
case(2016,3,1,'5 10 25\n3 4 5',1)
case(2017,2,1,'5 1 9 5\n7 5 3\n2 4 6 8',18);case(2017,2,2,'5 9 2 8\n9 4 7 3\n3 8 6 5',9)
case(2017,3,1,'12',3);case(2017,3,1,'1024',31);case(2017,3,1,'1',0);case(2017,3,2,'747',806);case(2017,3,2,'1',2)
case(2018,2,1,'abcdef\nbababc\nabbcde\nabcccd\naabcdd\nabcdee\nababab',12);case(2018,2,2,'abcde\nfghij\nklmno\npqrst\nfguij\naxcye\nwvxyz','fgij')
both(2018,3,'#1 @ 1,3: 4x4\n#2 @ 3,1: 4x4\n#3 @ 5,5: 2x2',4,3)
both(2019,3,'R8,U5,L5,D3\nU7,R6,D4,L4',6,30);both(2019,3,'R75,D30,R83,U83,L12,D49,R71,U7,L72\nU62,R66,U55,R34,D71,R55,D58,R83',159,610)
both(2021,3,'00100\n11110\n10110\n10111\n10101\n01111\n00111\n11100\n10000\n11001\n00010\n01010',198,230)
both(2022,3,'vJrwpWtwJgWrhcsFMMfFFhFp\njqHRNqRjqzjGDLGLrsFMfFZSrLrFZsSL\nPmmdzqPrVvPwwTWBwg\nwMqvLMZHhHMvwLHjbvcjnnSBnvTQFn\nttgJtRGJQctTZtZT\nCrZsJsPPZsGzwwsLwLmpwMDw',157,70)
both(2023,2,'Game 1: 3 blue, 4 red; 1 red, 2 green, 6 blue; 2 green\nGame 2: 1 blue, 2 green; 3 green, 4 blue, 1 red; 1 green, 1 blue\nGame 3: 8 green, 6 blue, 20 red; 5 blue, 4 red, 13 green; 5 green, 1 red\nGame 4: 1 green, 3 red, 6 blue; 3 green, 6 red; 3 green, 15 blue, 14 red\nGame 5: 6 red, 1 blue, 3 green; 2 blue, 1 red, 2 green',8,2286)
both(2023,3,'467..114..\n...*......\n..35..633.\n......#...\n617*......\n.....+.58.\n..592.....\n......755.\n...$.*....\n.664.598..',4361,467835)
both(2024,2,'7 6 4 2 1\n1 2 7 8 9\n9 7 6 2 1\n1 3 2 4 5\n8 6 4 4 1\n1 3 6 7 9',2,4)
case(2024,3,1,'xmul(2,4)%&mul[3,7]!@^do_not_mul(5,5)+mul(32,64]then(mul(11,8)mul(8,5))',161);case(2024,3,2,"xmul(2,4)&mul[3,7]!^don't()_mul(5,5)+mul(32,64](mul(11,8)undo()?mul(8,5))",48)
both(2025,1,'L68\nL30\nR48\nL5\nR60\nL55\nL1\nL99\nR14\nL82',3,6);both(2025,1,'L50\nL100\nR200\nR1\nL1',4,5)
both(2025,2,'11-22,95-115,998-1012',33+99+1010,33+99+111+999+1010)
both(2025,3,'987654321111111\n811111111111119\n234234234234278\n818181911112111',357,3121910778619)
both(2026,3,'#####\n'*5,30,50)
case(2026,4,1,'a?a?\n?b?b\nabc',5);case(2026,4,2,'a?c\na?c',3)

case(2019,2,1,','.join(map(str,[1,0,0,0,99,0,0,0,0,0,0,0,7])),9)
case(2019,2,2,','.join(map(str,[1,0,0,0,99,19690719]+[0]*94)),5)
# New independent cases for the rest of 2025. No personalized inputs.
both(2025,4,'@@@\n@@@\n@@@',4,9)
both(2025,4,'@.@\n...\n@.@',4,4)
both(2025,5,'1-4\n3-6\n9-10\n\n0\n1\n5\n7\n10',3,8)
both(2025,5,'10-12\n13-15\n\n12\n15\n16',2,6)
both(2025,6,'12  3\n 4 56\n*   +',107,65)
both(2025,7,'..S..\n..^..\n.^.^.\n.....',3,4)
both(2025,7,'..S..\n..^..\n.^.^.\n..^..\n.....',4,6)
x='1,0,0\n2,0,0\n10,0,0\n30,0,0';case(2025,8,1,x,2,'--pairs','1');case(2025,8,2,x,300)
both(2025,9,'1,1\n5,1\n5,3\n1,3',15,15)
both(2025,9,'0,0\n5,0\n5,1\n1,1\n1,4\n0,4',30,12)
both(2025,10,'[##.] (0,1) (1,2) (2) {3,5,4}',1,7)
both(2025,10,'[##] (0) (1) (0,1) {4,5}',1,5)
both(2025,11,'you: a b\na: out\nb: out\nsvr: dac fft a\ndac: fft\nfft: out',2,1)
case(2025,12,1,'0:\n##\n\n1:\n##\n##\n\n3x2: 3 0\n1x4: 0 1\n2x2: 0 1\n2x2: 3 0',2)


LANGUAGES = {'.py': 'python', '.js': 'javascript', '.cpp': 'cpp',
             '.ts': 'typescript', '.java': 'java', '.rs': 'rust'}
REL_PATH = re.compile(r'(\d{4})/day-(\d\d)/part-([12])/[^/]+/[^/]+')
FIELDS = {'year', 'day', 'part', 'input', 'expected', 'args', 'label'}


def released_parts(root):
    """Read the authored guide as data without evaluating catalog JavaScript."""
    valid = set()
    years = set()
    year = None
    for line_number, line in enumerate((root / 'data/guide.txt').read_text(encoding='utf-8').splitlines(), 1):
        line = line.strip()
        if not line or line.startswith('#'):
            continue
        if re.fullmatch(r'20\d\d', line):
            year = int(line)
            if year in years:
                raise ValueError(f'guide.txt:{line_number}: repeated year {year}')
            years.add(year)
            day = 0
            continue
        fields = line.split('|')
        if year is None or len(fields) != 5:
            raise ValueError(f'guide.txt:{line_number}: malformed day')
        day += 1
        if day > 25:
            raise ValueError(f'guide.txt:{line_number}: day {day} is out of range')
        valid.add((year, day, 1))
        if 'No second computational' not in fields[4]:
            valid.add((year, day, 2))
    return valid


def normalized_input(text):
    return (text if text.endswith('\n') else text + '\n').encode('utf-8')


def load_case_shards(root):
    valid = released_parts(root)
    all_cases = {}
    seen = {}

    def add(key, text, expected, args, source, label, legacy=False):
        payload = normalized_input(text)
        identity = key, payload, tuple(args)
        if identity in seen:
            previous_source, previous_expected = seen[identity]
            if legacy and expected == previous_expected:
                # A few inherited examples are repeated verbatim; count them only once.
                return
            raise ValueError(f'{source}: duplicate case for {key} (first defined in {previous_source})')
        seen[identity] = source, expected
        all_cases.setdefault(key, []).append(
            (payload, expected, tuple(args), source, label)
        )

    for key, examples in cases.items():
        if key not in valid:
            raise ValueError(f'legacy cases point to a missing or ceremonial part: {key}')
        for number, (text, expected, args) in enumerate(examples, 1):
            add(key, text, expected, args, f'scripts/test-solutions.py:legacy:{key}:{number}',
                'Inherited sample or custom case', legacy=True)

    for shard in sorted((root / 'data/test-cases').glob('*.json')):
        try:
            fixtures = json.loads(shard.read_text(encoding='utf-8'), object_pairs_hook=unique_json_object)
        except (ValueError, OSError) as exc:
            raise ValueError(f'{shard.name}: {exc}') from exc
        if not isinstance(fixtures, list) or not fixtures:
            raise ValueError(f'{shard.name}: expected a non-empty array of cases')
        for number, entry in enumerate(fixtures, 1):
            source = f'{shard.relative_to(root).as_posix()}:{number}'
            if not isinstance(entry, dict) or entry.keys() - FIELDS:
                raise ValueError(f'{source}: case must be an object with only the documented fields')
            key = tuple(entry.get(field) for field in ('year', 'day', 'part'))
            if not all(type(value) is int for value in key) or key not in valid:
                raise ValueError(f'{source}: invalid, unreleased, or ceremonial puzzle identifier {key}')
            text, expected = entry.get('input'), entry.get('expected')
            args, label = entry.get('args', []), entry.get('label', 'Sample or custom case')
            if not isinstance(text, str) or not isinstance(expected, str):
                raise ValueError(f'{source}: input and expected must be strings')
            if not expected or expected != expected.strip():
                raise ValueError(f'{source}: expected must be non-empty without surrounding whitespace')
            if not isinstance(args, list) or any(not isinstance(a, str) or '\0' in a for a in args):
                raise ValueError(f'{source}: args must be an array of valid strings')
            if not isinstance(label, str) or not label.strip():
                raise ValueError(f'{source}: label must be a non-empty string')
            add(key, text, expected, args, source, label)
    return all_cases


def unique_json_object(pairs):
    fields = {}
    for key, value in pairs:
        if key in fields:
            raise ValueError(f'duplicate JSON field {key!r}')
        fields[key] = value
    return fields


def source_key(path):
    match = REL_PATH.fullmatch(path)
    if not match:
        raise ValueError(f'malformed generated source path: {path}')
    return tuple(map(int, match.groups()))


def expected_output(stdout, expected, legacy):
    trimmed = stdout.strip()
    if trimmed == expected or not legacy or '\n' in expected:
        return trimmed
    # Some preserved implementations print historical labels/preamble. New shard tests
    # are exact stdout comparisons to prevent partial or misleading matches.
    return trimmed.splitlines()[-1].rsplit(':', 1)[-1].strip() if trimmed else ''


@lru_cache(maxsize=1)
def java_source_mode():
    """The JRE may provide an embedded compiler even without a javac executable."""
    try:
        modules = sp.run(['java', '--list-modules'], capture_output=True, text=True,
                         timeout=10, check=True).stdout.splitlines()
        return any(module.partition('@')[0] == 'jdk.compiler' for module in modules)
    except (OSError, sp.SubprocessError, UnicodeError):
        return False


def execute(f, relative, fixtures, timeout, run_started):
    extension = f.suffix
    # Execute exactly the bytes used for the digest, even if another process
    # starts rebuilding the generated tree while this run is in progress.
    content = f.read_bytes()
    record = {'sha256': hashlib.sha256(content).hexdigest(),
              'status': 'untested', 'message': '', 'run_started_utc': run_started}
    tests = fixtures.get(source_key(relative), [])
    if not tests:
        record.update(reason='no-fixtures', message='No test case defined.')
        return relative, record

    required = {'.py': [], '.js': ['node'], '.ts': ['node'], '.cpp': ['g++'],
                '.java': ['java'], '.rs': ['rustc']}[extension]
    missing = [tool for tool in required if not shutil.which(tool)]
    if extension == '.java' and not missing and not shutil.which('javac') and not java_source_mode():
        missing.append('javac or Java source-file mode')
    if missing:
        record.update(reason='toolchain-unavailable', message=f'Toolchain unavailable: {", ".join(missing)}.')
        return relative, record

    def run(cmd, cwd):
        return sp.run(cmd, cwd=cwd, capture_output=True, text=True, timeout=timeout, check=True).stdout

    try:
        with TemporaryDirectory(prefix='cce-test-') as folder:
            work = Path(folder)
            (work / f.name).write_bytes(content)
            name = f.name
            if extension == '.py':
                cmd = [sys.executable, name]
            elif extension == '.js':
                cmd = ['node', name]
            elif extension == '.ts':
                cmd = ['node', '--experimental-strip-types', name]
            elif extension == '.cpp':
                run(['g++', '-std=c++17', '-O2', name, '-o', 'solution'], work)
                cmd = ['./solution']
            elif extension == '.java':
                if shutil.which('javac'):
                    run(['javac', name], work)
                    cmd = ['java', 'Solution']
                else:
                    cmd = ['java', name]
            elif extension == '.rs':
                run(['rustc', '-O', name, '-o', 'solution'], work)
                cmd = ['./solution']
            record['cases'] = []
            for payload, expected, args, source, label in tests:
                (work / 'input.txt').write_bytes(payload)
                evidence = {'expected': expected, 'actual': None, 'arguments': list(args),
                            'fixture': source, 'label': label,
                            'input_sha256': hashlib.sha256(payload).hexdigest()}
                record['cases'].append(evidence)
                out = run(cmd + list(args), work)
                actual = expected_output(out, expected, ':legacy:' in source)
                evidence['actual'] = actual
                if actual != expected:
                    raise AssertionError(f'{source}: expected {expected!r}, got {out.strip()!r}')
        answer_list = ', '.join(entry[1] for entry in tests)
        record.update(status='sample-tested',
                      message=f'{len(tests)} reproducible sample/custom case(s) passed; expected output(s): {answer_list}.')
    except (OSError, sp.SubprocessError, AssertionError, UnicodeError) as exc:
        stderr = getattr(exc, 'stderr', '') or ''
        if isinstance(stderr, bytes):
            stderr = stderr.decode('utf-8', errors='replace')
        record.update(status='failed', message=(str(exc) + (' ' + stderr if stderr else ''))[:750])
    return relative, record


def write_ledger(path, results):
    path.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(prefix='.cce-ledger-', dir=path.parent) as folder:
        temp = Path(folder) / 'ledger.json'
        temp.write_text(json.dumps(dict(sorted(results.items())), indent=2) + '\n', encoding='utf-8')
        temp.replace(path)


def main():
    parser = argparse.ArgumentParser(description='Execute Advent of Code sample/custom tests on generated sources.')
    parser.add_argument('--year', type=int, action='append', help='restrict to this year; repeatable')
    parser.add_argument('--day', type=int, action='append', help='restrict to this day; repeatable; requires --year')
    parser.add_argument('--language', action='append', choices=tuple(LANGUAGES.values()),
                        help='restrict to this language; repeatable')
    parser.add_argument('--ledger', type=Path, default=ROOT / 'data/code-tests.json',
                        help='write to this ledger instead of data/code-tests.json')
    parser.add_argument('--jobs', type=int, default=6)
    parser.add_argument('--timeout', type=int, default=45, help='per compilation or case, in seconds')
    parser.add_argument('--require-all', action='store_true', help='return failure if any selected source was not tested')
    parser.add_argument('--list-fixtures', action='store_true', help='validate and list fixture counts; execute nothing')
    options = parser.parse_args()
    if options.day and not options.year:
        parser.error('--day requires --year')
    if not 1 <= options.jobs <= 32 or options.timeout < 1:
        parser.error('--jobs must be 1–32 and --timeout must be positive')

    def selected(key, ext=None):
        return ((not options.year or key[0] in options.year)
                and (not options.day or key[1] in options.day)
                and (ext is None or not options.language or LANGUAGES.get(ext) in options.language))

    try:
        fixtures = load_case_shards(ROOT)
        valid = released_parts(ROOT)
        if options.year and any(y not in {k[0] for k in valid} for y in options.year):
            raise ValueError('requested year is not in the official-release guide')
        if options.day and any(not any((y, d, 1) in valid for y in options.year) for d in options.day):
            raise ValueError('requested day is not in the release guide for the specified years')
        if options.list_fixtures:
            for key, rows in sorted(fixtures.items()):
                if selected(key):
                    print(f'{key[0]}-{key[1]:02d}-{key[2]}: {len(rows)} case(s)')
            return 0

        sources = ROOT / 'solutions'
        files = []
        for file in sorted(sources.rglob('*')):
            if not file.is_file() or file.suffix not in LANGUAGES:
                continue
            relative = file.relative_to(sources).as_posix()
            key = source_key(relative)
            if key not in valid:
                raise ValueError(f'generated source for unavailable or ceremonial part: {relative}')
            if file.parent.name != LANGUAGES[file.suffix]:
                raise ValueError(f'generated source language directory conflicts with extension: {relative}')
            if selected(key, file.suffix):
                files.append((file, relative))
        if not files:
            raise ValueError('no matching generated sources; build the site first and check your filters')
        previous = (json.loads(options.ledger.read_text(encoding='utf-8'), object_pairs_hook=unique_json_object)
                    if options.ledger.exists() else {})
        if not isinstance(previous, dict) or any(not isinstance(value, dict) for value in previous.values()):
            raise ValueError('invalid existing test ledger')
        if any(not REL_PATH.fullmatch(relative) or Path(relative).suffix not in LANGUAGES
               for relative in previous):
            raise ValueError('invalid source path in existing test ledger')
    except (OSError, ValueError, UnicodeError) as exc:
        parser.exit(2, f'error: {exc}\n')

    run_started = datetime.now(timezone.utc).isoformat(timespec='seconds')
    # Preserve other scopes byte-for-byte at the record level; discard stale
    # records for deleted sources only inside the requested scope.
    results = {path: record for path, record in previous.items()
               if not selected(source_key(path), Path(path).suffix)}
    attempted = Counter()

    def job(pair):
        return execute(pair[0], pair[1], fixtures, options.timeout, run_started)

    with ThreadPoolExecutor(max_workers=options.jobs) as pool:
        for path, current in pool.map(job, files):
            print(current['status'], path, current['message'], flush=True)
            attempted[current['status']] += 1
            prior = previous.get(path, {})
            retained = (current.get('reason') == 'toolchain-unavailable'
                        and prior.get('status') == 'sample-tested'
                        and prior.get('sha256') == current['sha256'])
            if retained:
                # Report exact-source historical evidence without counting it as a
                # fresh pass. A missing toolchain never certifies changed source.
                message = prior.get('historical_message', prior.get('message', ''))
                results[path] = {**prior, 'historical_message': message,
                                 'message': f'Historical result; not rerun: {current["message"]} {message}',
                                 'last_attempt': current}
            else:
                results[path] = current
    write_ledger(options.ledger, results)
    print('Current run:', ', '.join(f'{key}={value}' for key, value in sorted(attempted.items())))
    return int(bool(attempted['failed'] or (options.require_all and attempted['untested'])))


if __name__ == '__main__':
    sys.exit(main())
