// The site's settings and its two additions to docsify: the theme button, and on the long lists
// a filter, with copy buttons on the ID pages. No build step: this file is served as it is.

// Pages that moved. An old address goes to the page, and the section, that has its content now.
const moved = {
  'Home': '/',
  'MOD-FORMAT': '/REFERENCE',
  'concepts/lua-scripts': '/lua/first-script',
  'assets/cameras/(\\w+)': '/assets/cameras?id=$1',
  'assets/garden/(\\w+)': '/assets/demon-haunt?id=$1',
  'assets/localization/(\\w+)': '/assets/names-and-profiles?id=$1',
  'lua/functions': '/game/',
  'assets/demons/(DevilAssetTable|DevilMsgTable|EventUnitePosition)': '/assets/demon-setup?id=$1',
};
function follow() {
  const path = decodeURI(location.hash).replace(/^#\/?/, '').split('?')[0].replace(/\.md$/, '');
  for (const [old, now] of Object.entries(moved)) {
    const found = path.match(new RegExp(`^${old}$`));
    if (found) return location.replace('#' + now.replace('$1', (found[1] || '').toLowerCase()));
  }
}
follow();
addEventListener('hashchange', follow); // Added before docsify's own, so it only sees the new address.

function themeButton() {
  const root = document.documentElement;
  const button = document.createElement('button');
  button.className = 'theme';
  button.type = 'button';
  const label = () => { button.textContent = root.dataset.theme === 'dark' ? 'Light theme' : 'Dark theme'; };
  button.onclick = () => {
    root.dataset.theme = root.dataset.theme === 'dark' ? 'light' : 'dark';
    try { localStorage.setItem('infinifusion-theme', root.dataset.theme); } catch (e) {}
    label();
  };
  label();
  document.querySelector('.sidebar .app-name').after(button);
}

// Lower case, without accents, so "tzitzimitl" and "qadistu" find what they mean.
const plain = text => text.normalize('NFD').replace(/[\u0300-\u036f]/g, '').toLowerCase();

function filterList(article, ids) {
  // An ID list starts with a number; a table that explains the page does not.
  const tables = [...article.querySelectorAll('table')]
    .filter(table => !ids || /^\d+$/.test(table.tBodies[0].rows[0].cells[0].textContent.trim()));
  for (const table of ids ? tables : []) {
    const entry = [...table.querySelectorAll('th')].findIndex(th => th.textContent === 'Entry');
    for (const row of table.tBodies[0].rows)
      for (const cell of row.cells)
        if (cell.cellIndex === 0 || cell.cellIndex === entry || cell.querySelector('code'))
          for (const part of cell.querySelector('code') ? cell.querySelectorAll('code') : [cell]) {
            const button = document.createElement('button');
            button.className = 'copy';
            button.type = 'button';
            button.append(...part.childNodes);
            part.append(button);
          }
  }
  const rows = tables.flatMap(table => [...table.tBodies[0].rows]);
  const texts = rows.map(row => plain(row.textContent));
  const box = document.createElement('form');
  box.className = 'filter';
  box.innerHTML = '<label for="filter">Find in this list</label>' +
    '<input id="filter" type="search" autocomplete="off" spellcheck="false" placeholder="' + (ids ? 'A name, a number or a label' : 'Part of a name, or what it does') + '">' +
    '<output for="filter"></output>';
  const [input, output] = [box.querySelector('input'), box.querySelector('output')];

  const apply = () => {
    const words = plain(input.value).split(/\s+/).filter(Boolean);
    let shown = 0;
    rows.forEach((row, i) => {
      // A bare number is an ID, and finds the IDs that start with it.
      const fits = words.every(word => ids && /^\d+$/.test(word)
        ? row.cells[0].textContent.startsWith(String(Number(word))) : texts[i].includes(word));
      row.hidden = !fits;
      shown += fits;
    });
    article.classList.toggle('filtering', words.length > 0);
    for (const part of article.children) {
      const table = part.querySelector('table');
      if (table) part.hidden = words.length > 0 && !(tables.includes(table) && table.querySelector('tbody tr:not([hidden])'));
    }
    // A heading stays while a table under it, up to the next heading of its level, still shows.
    for (const heading of article.querySelectorAll('h2, h3')) {
      let any = false;
      for (let next = heading.nextElementSibling; next; next = next.nextElementSibling) {
        if (/^H[1-6]$/.test(next.tagName) && next.tagName <= heading.tagName) break;
        any = any || (next.classList.contains('table') && !next.hidden);
      }
      heading.classList.toggle('empty', !any);
    }
    output.textContent = words.length ? `${shown} of ${rows.length} rows` : `${rows.length} rows`;
    // With the keyboard: a short result can be reached and copied; hundreds of stops would be in the way.
    article.querySelectorAll('.copy').forEach(b => { b.tabIndex = words.length && shown <= 20 ? 0 : -1; });
  };
  let waiting;
  input.oninput = () => { clearTimeout(waiting); waiting = setTimeout(apply, 80); };
  box.onsubmit = event => event.preventDefault();
  const copy = event => {
    const button = event.target.closest('.copy');
    if (!button) return;
    navigator.clipboard.writeText(button.textContent).then(
      () => { output.textContent = `Copied ${button.textContent}`; },
      () => { output.textContent = 'The browser did not allow the copy'; });
    button.classList.add('copied');
    setTimeout(() => button.classList.remove('copied'), 900);
  };
  for (const table of tables) table.addEventListener('click', copy);
  article.querySelector('h1').after(box);
  apply();
}

// The function pages' sidebar has over 500 links: only its first two groups and the open page's own stay open.
// docsify hands a group's state on by its place, so the guides' sidebar is opened again after it.
let folded = false;
function foldSidebar(game) {
  document.querySelectorAll('.sidebar-nav .group-toggle').forEach((title, i) => {
    const group = title.parentElement;
    const open = !game || i < 2 || !!group.querySelector('.active');
    group.classList.toggle('collapse', !open);
    title.setAttribute('aria-expanded', open);
  });
  const active = document.querySelector('.sidebar-nav li.active');
  const sidebar = document.querySelector('.sidebar');
  if (active) sidebar.scrollTop += active.getBoundingClientRect().top - sidebar.clientHeight / 3;
}

// The search downloads every page of a section, 541 for the game's. search.json has them all in one request.
function searchInOneFile() {
  const base = new URL('.', location).pathname;
  const files = {};
  Docsify.get = url => {
    const page = new URL(url, location).pathname.slice(base.length);
    const file = page.startsWith('game/') ? 'game/search.json' : 'search.json';
    files[file] ??= fetch(file).then(answer => (answer.ok ? answer.json() : Promise.reject(answer.status)));
    return {
      // Each page is a task of its own, so the reader's page stays usable. Without the file nothing is
      // answered: the search would keep an incomplete index for a day.
      then: (found, missing) =>
        files[file].then(
          texts => setTimeout(() => (page in texts ? found(texts[page]) : missing())),
          () => {},
        ),
    };
  };
}

window.$docsify = {
  name: '<img class="for-dark" src="logo.svg" alt="Infinifusion"><img class="for-light" src="logo-light.svg" alt="Infinifusion">',
  nameLink: '#/',
  homepage: 'README.md',
  loadSidebar: true,
  // The game's functions have a sidebar, and so a search, of their own.
  alias: { '/game/(.*/)?_sidebar.md': '/game/_sidebar.md', '/.*/_sidebar.md': '/_sidebar.md' },
  relativePath: true,
  subMaxLevel: 2,
  maxLevel: 3,
  auto2top: true,
  collapsibleSidebarGroups: true,
  search: {
    namespace: 'infinifusion-4',
    pathNamespaces: ['/game'],
    placeholder: 'Search the site',
    noData: 'Nothing found',
    depth: 3,
  },
  copyCode: { buttonText: 'Copy', errorText: 'Not copied', successText: 'Copied' },
  plugins: [
    searchInOneFile,
    (hook, vm) => {
      hook.ready(themeButton);
      hook.doneEach(() => {
        const article = document.querySelector('.markdown-section');
        const heading = article.querySelector('h1');
        const home = /^\/(README)?$/.test(vm.route.path);
        document.title = home || !heading ? 'Infinifusion' : `${heading.textContent.trim()} - Infinifusion`;
        document.body.classList.toggle('home', home);
        const ids = /^\/ids\/(?!README$)./.test(vm.route.path);
        const list = ids || /^\/game\/(engine\/)?functions$/.test(vm.route.path);
        document.body.classList.toggle('wide', list);
        article.classList.remove('filtering'); // The element outlives its page.
        const frames = [...article.querySelectorAll('table')].map(table => {
          const frame = document.createElement('div');
          frame.className = 'table';
          table.replaceWith(frame);
          frame.append(table);
          return frame;
        });
        // Wider than the page: it scrolls by itself, so the keyboard must be able to reach it.
        // All are measured before any is changed: a page has up to 470, and each change costs a layout.
        for (const frame of frames.filter(frame => frame.scrollWidth > frame.clientWidth)) {
          frame.tabIndex = 0;
          frame.setAttribute('role', 'region');
          frame.setAttribute('aria-label', 'Table');
        }
        if (list) filterList(article, ids);
        const game = vm.route.path.startsWith('/game/');
        if (game || folded) foldSidebar(game);
        folded = game;
        // On a phone the open menu covers the page. docsify keeps it open where a page has sections.
        if (matchMedia('(max-width: 640px)').matches && document.querySelector('.sidebar.show'))
          document.querySelector('.sidebar-toggle').click();
      });
    },
  ],
};
