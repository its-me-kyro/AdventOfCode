"""Browser smoke test; set CCE_TEST_URL for real navigation, or inject local assets."""
from playwright.sync_api import sync_playwright
from pathlib import Path
from urllib.parse import urlsplit
import re, zipfile, os
root=Path(__file__).resolve().parents[1]
with sync_playwright() as p:
    browser=p.chromium.launch(executable_path=os.environ.get('CHROMIUM_PATH','/usr/bin/chromium'),headless=True,args=['--no-sandbox'])
    page=browser.new_page(accept_downloads=True,viewport={'width':1440,'height':900});errors=[];page.on('pageerror',lambda e:errors.append(str(e)))
    url=os.environ.get('CCE_TEST_URL')
    if url:
        page.goto(url);page.wait_for_selector('.station')
        if url.startswith(('http://127.0.0.1:', 'http://localhost:')):
            page.context.grant_permissions(['clipboard-read','clipboard-write'])
    else:
        html=re.sub(r'<script src="[^"]+"></script>','',(root/'index.html').read_text()).replace('<link rel="stylesheet" href="assets/styles.css">','');page.set_content(html)
        page.add_style_tag(path=root/'assets/styles.css')
        for f in ['data/catalog.js','assets/zip.js','assets/app.js']:page.add_script_tag(path=root/f)
    catalog=page.evaluate('window.AOC_DATA.files')
    def go(route,selector):
        page.evaluate('(r)=>location.hash=r',route);page.wait_for_selector(selector)
    def download(selector,years):
        with page.expect_download() as info:page.locator(selector).click()
        with zipfile.ZipFile(info.value.path()) as z:
            assert z.testzip() is None
            expected={k:v for k,v in catalog.items() if k.split('/')[0] in years};assert set(z.namelist())==set(expected);assert all(z.read(k).decode()==v for k,v in expected.items())
        print('PASS ZIP',info.value.suggested_filename,len(expected))
    # Verify the exact UI targets without clicking GitHub's account-level Star action.
    github = page.locator('#star-repository').get_attribute('href')
    parsed_repo=urlsplit(github)
    assert parsed_repo.scheme=='https' and parsed_repo.netloc=='github.com'
    assert not (parsed_repo.query or parsed_repo.fragment) and re.fullmatch(r'/[\w.-]+/[\w.-]+',parsed_repo.path)
    guide = github + '/blob/HEAD/CONTRIBUTING.md'
    for locator, expected in [('#star-repository', github), ('#contribute-link', guide)]:
        action=page.locator(locator)
        assert action.is_visible()
        assert action.get_attribute('href')==expected and action.get_attribute('target')=='_blank'
        assert 'noopener' in action.get_attribute('rel').split()
    years = page.evaluate('Object.keys(window.AOC_DATA.counts)')
    assert page.locator('.station').count()==len(years)
    download('[data-action="download-2020"]',{'2020'})
    page.locator('[data-year="2020"]').check();page.locator('[data-year="2026"]').check();download('[data-action="download-selected"]',{'2020','2026'})
    page.locator('[data-action="select-all"]').click();assert page.locator('[data-year]:checked').count()==len(years)
    download('[data-action="download-all"]',set(years))
    page.locator('[data-action="clear"]').click();assert page.locator('[data-action="download-selected"]').is_disabled()
    page.locator('#query').fill('Rambunctious Recitation');assert page.locator('#results article').count()==1;page.locator('#results article a').click();page.wait_for_selector('#code-1');assert 'spoken_at' in page.locator('#code-1').inner_text();assert '175594' in page.locator('#test-2').inner_text()
    with page.expect_download() as info:page.locator('[data-action="file-1"]').click()
    assert info.value.suggested_filename=='solution.py';assert Path(info.value.path()).read_text()==catalog['2020/day-15/part-1/python/solution.py']
    go('#/2020/1','#code-1');page.locator('[data-part="1"]').select_option(label='JavaScript');assert 'require' in page.locator('#code-1').inner_text();assert 'sample-tested' in page.locator('#test-1').inner_text()
    if url and url.startswith(('http://127.0.0.1:', 'http://localhost:')):
        page.locator('[data-action="copy-1"]').click()
        assert page.evaluate('navigator.clipboard.readText()')==page.locator('#code-1').text_content()
        print('PASS exact browser clipboard contents')
    if page.evaluate('AOC_DATA.records.some(r => r.year===2015 && r.day===5 && r.parts[0].explanation)'):
        go('#/2015/5','.solution-explanation')
        assert page.locator('.solution-explanation').count()==2
        assert all(page.locator('.solution-explanation').nth(i).text_content().strip() for i in range(2))
    page.locator('#theme').click();assert page.locator('html').get_attribute('data-theme')=='light'
    page.set_viewport_size({'width':390,'height':844});go('#/2020/15','#code-1');assert page.evaluate('document.documentElement.scrollWidth<=innerWidth')
    go('#/run','.run-guide');assert 'hi.kyro@tuta.io' in page.locator('.run-guide').inner_text();assert page.locator('a[href="mailto:hi.kyro@tuta.io"]').count()>=2;assert page.evaluate('document.documentElement.scrollWidth<=innerWidth')
    assert '2020 Day 15' not in page.locator('.run-guide').inner_text()
    for idx,filename,cmd in [(0,'solution.py','py solution.py'),(1,'solution.js','node solution.js'),(2,'solution.cpp','g++ -std=c++17'),(3,'solution.ts','npx tsx'),(4,'Solution.java','javac Solution.java'),(5,'solution.rs','rustc -O')]:
        page.locator('#setup-language').select_option(str(idx))
        assert page.locator('#setup-filename').inner_text()==filename
        assert filename in page.locator('#setup-tree').inner_text()
        assert cmd in page.locator('#setup-run').inner_text()
        assert page.locator('#setup-install a').get_attribute('href').startswith('https://')
        assert 'apk add' in page.locator('#setup-mobile').inner_text() and 'pkg install' in page.locator('#setup-mobile').inner_text()
        assert page.evaluate('document.documentElement.scrollWidth<=innerWidth')
    page.locator('#setup-language').select_option('1')
    assert 'node --version' in page.locator('#setup-install').inner_text()
    assert 'https://nodejs.org/' in page.locator('#setup-install a').get_attribute('href')
    print('PASS all six beginner language setup choices on mobile viewport')
    page.locator('nav a[href="#/credits"]').click()
    page.wait_for_selector('#credits-rows .credit-puzzle')
    page.locator('#credits-year').select_option('')
    assert page.locator('#credits-rows .credit-puzzle').count()==page.evaluate(
        'AOC_DATA.records.reduce((n,r)=>n+r.parts.reduce((s,p)=>s+p.files.length,0),0)')
    credit_link=page.get_by_role('link',name='Contribute a solution',exact=True)
    assert credit_link.get_attribute('href')==guide and credit_link.get_attribute('target')=='_blank'
    for width in (320,390,768):
        page.set_viewport_size({'width':width,'height':844})
        assert page.locator('#star-repository').is_visible() and page.locator('#contribute-link').is_visible()
        assert credit_link.is_visible() and page.evaluate('document.documentElement.scrollWidth<=innerWidth')
    page.set_viewport_size({'width':390,'height':844})
    print('PASS GitHub repository and contribution links on desktop and mobile')
    assert page.evaluate('document.documentElement.scrollWidth<=innerWidth')
    page.locator('#credits-year').select_option('2020')
    page.locator('#credits-query').fill('Rambunctious Recitation')
    assert page.locator('#credits-rows .credit-puzzle').count()==page.evaluate(
        'AOC_DATA.records.find(r=>r.year===2020&&r.day===15).parts.reduce((s,p)=>s+p.files.length,0)')
    assert page.locator('#credits-rows li').count()>=6
    page.locator('#credits-rows .credit-puzzle').first.click();page.wait_for_selector('#credit-1')
    assert 'Christmas Code Express Core' in page.locator('#credit-1').inner_text()
    page.locator('[data-part="1"]').select_option(label='JavaScript')
    assert 'Christmas Code Express Core' in page.locator('#credit-1').inner_text()
    print('PASS credits navigation, year and search filtering, puzzle links, language-panel credit and mobile width')
    attributed=page.evaluate('''AOC_DATA.records.flatMap(r => r.parts.flatMap(p => p.files
        .map((f, i) => ({year:r.year, day:r.day, number:p.number, i, authors:f.contributors}))
        .filter(f => f.authors.length)))''')
    for entry in attributed:
        go(f"#/{entry['year']}/{entry['day']}",f"#credit-{entry['number']}")
        page.locator(f"[data-part='{entry['number']}']").select_option(str(entry['i']))
        for author in entry['authors']:
            assert page.locator(f"#credit-{entry['number']}").get_by_role('link',name=f'@{author}',exact=True).get_attribute('href')==f'https://github.com/{author}'
    if attributed:
        go('#/credits','#credits-query')
        page.locator('#credits-year').select_option('')
        first_author=attributed[0]['authors'][0]
        page.locator('#credits-query').fill('@'+first_author)
        assert page.locator('#credits-rows a.credit-puzzle').count()>=1
        print(f'PASS named contributor links for {len(attributed)} implementations')

    go('#/coverage','#audit-rows');assert page.locator('#audit-rows tr').count()==page.evaluate('Object.values(AOC_DATA.counts).reduce((s,c)=>s+c.computationalParts,0)')
    page.locator('#audit-filter').select_option('complete');assert page.locator('#audit-rows tr').count()==page.evaluate('Object.values(AOC_DATA.counts).reduce((s,c)=>s+c.verifiedThreeLanguageParts,0)')
    # Audit every page and every language option against the exact in-memory catalog.
    records=page.evaluate('window.AOC_DATA.records.map(r=>({year:r.year,day:r.day,parts:r.parts.map(p=>({number:p.number,ceremony:p.ceremony,files:p.files.map(f=>({language:f.language,code:f.code,status:f.test.status,cases:f.test.cases||[]}))}))}))')
    checked=0
    for r in records:
        page.evaluate('(r)=>{location.hash=`#/${r.year}/${r.day}`;window.dispatchEvent(new HashChangeEvent("hashchange"));}',r)
        assert page.evaluate('document.documentElement.scrollWidth<=innerWidth'), (r['year'],r['day'],'mobile overflow')
        for p in r['parts']:
            number=p['number'];files=p['files']
            if p['ceremony']:continue
            sel=page.locator(f'[data-part="{number}"]')
            assert sel.count()==1,(r['year'],r['day'],number)
            if not files:
                assert sel.is_disabled() and page.locator(f'#code-{number}').count()==0
                continue
            for i,f in enumerate(files):
                sel.select_option(str(i));assert page.locator(f'#code-{number}').text_content()==f['code'],(r['year'],r['day'],number,f['language'])
                assert f['status'] in page.locator(f'#test-{number}').text_content()
                for c in f['cases']:
                    if f['status']=='sample-tested':
                        assert f"expected {c['expected']} · actual {c['actual']}" in page.locator(f'#result-{number}').text_content()
                checked+=1
    assert checked==page.evaluate('Object.values(AOC_DATA.counts).reduce((s,c)=>s+c.codeFiles,0)'),checked
    print(f'PASS all {len(records)} puzzle pages and {checked} individual code views')
    assert not errors,errors;browser.close();print('PASS search, code rendering, source download, language switch, theme switch, how-to guide, contact, mobile width and no JavaScript errors')
