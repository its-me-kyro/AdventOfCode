/**
 * Advent of Code Solutions — main application logic
 */

(function () {
  "use strict";

  // ─── DOM refs ────────────────────────────────────────────
  const $ = (sel, ctx = document) => ctx.querySelector(sel);
  const $$ = (sel, ctx = document) => [...ctx.querySelectorAll(sel)];

  const grid = $("#solution-grid");
  const emptyState = $("#empty-state");
  const resultsCount = $("#results-count");
  const searchInput = $("#search-input");
  const yearFilter = $("#year-filter");
  const langFilter = $("#lang-filter");
  const partFilter = $("#part-filter");
  const resetBtn = $("#reset-filters");

  const modal = $("#solution-modal");
  const modalTitle = $("#modal-title");
  const modalMeta = $("#modal-meta");
  const modalLang = $("#modal-lang");
  const codeBlock = $("#code-block");
  const copyBtn = $("#copy-code-btn");
  const closeModalBtn = $("#close-modal");
  const inputHelp = $("#input-help-content");
  const githubLink = $("#github-link");
  const aocLink = $("#aoc-link");

  const themeToggle = $("#theme-toggle");
  const themeIcon = $("#theme-icon");
  const hljsDark = $("#hljs-dark");
  const hljsLight = $("#hljs-light");

  let currentCode = "";
  let currentSolution = null;

  // ─── Theme ───────────────────────────────────────────────
  function getPreferredTheme() {
    const stored = localStorage.getItem("aoc-theme");
    if (stored) return stored;
    return window.matchMedia("(prefers-color-scheme: light)").matches ? "light" : "dark";
  }

  function applyTheme(theme) {
    document.documentElement.setAttribute("data-theme", theme);
    localStorage.setItem("aoc-theme", theme);

    if (theme === "light") {
      themeIcon.setAttribute("icon", "mdi:white-balance-sunny");
      hljsDark.disabled = true;
      hljsLight.disabled = false;
    } else {
      themeIcon.setAttribute("icon", "mdi:weather-night");
      hljsDark.disabled = false;
      hljsLight.disabled = true;
    }
  }

  themeToggle.addEventListener("click", () => {
    const next = document.documentElement.getAttribute("data-theme") === "dark" ? "light" : "dark";
    applyTheme(next);
  });

  applyTheme(getPreferredTheme());

  // ─── Stats ───────────────────────────────────────────────
  function computeStats() {
    const years = new Set(SOLUTIONS.map((s) => s.year));
    const langs = new Set(SOLUTIONS.map((s) => s.language));
    // Approximate stars: each completed part = 1 star
    const stars = SOLUTIONS.length;

    $("#stat-solutions").textContent = SOLUTIONS.length;
    $("#stat-years").textContent = years.size;
    $("#stat-languages").textContent = langs.size;
    $("#stat-stars").textContent = stars;
  }

  // ─── Filters population ──────────────────────────────────
  function populateFilters() {
    const years = [...new Set(SOLUTIONS.map((s) => s.year))].sort((a, b) => b - a);
    const langs = [...new Set(SOLUTIONS.map((s) => s.languageLabel))].sort();

    years.forEach((y) => {
      const opt = document.createElement("option");
      opt.value = y;
      opt.textContent = y;
      yearFilter.appendChild(opt);
    });

    langs.forEach((l) => {
      const opt = document.createElement("option");
      opt.value = l.toLowerCase();
      opt.textContent = l;
      langFilter.appendChild(opt);
    });
  }

  // ─── Filtering & rendering ───────────────────────────────
  function getFiltered() {
    const q = searchInput.value.trim().toLowerCase();
    const year = yearFilter.value;
    const lang = langFilter.value;
    const part = partFilter.value;

    return SOLUTIONS.filter((s) => {
      if (year !== "all" && String(s.year) !== year) return false;
      if (lang !== "all" && s.language !== lang) return false;
      if (part !== "all" && String(s.part) !== part) return false;

      if (q) {
        const hay = `${s.year} day ${s.day} part ${s.part} ${s.languageLabel} ${s.title}`.toLowerCase();
        if (!hay.includes(q)) return false;
      }
      return true;
    });
  }

  function renderCards(list) {
    grid.innerHTML = "";

    if (list.length === 0) {
      emptyState.classList.remove("hidden");
      resultsCount.textContent = "0 solutions";
      return;
    }

    emptyState.classList.add("hidden");
    resultsCount.textContent = `${list.length} solution${list.length === 1 ? "" : "s"}`;

    list.forEach((s) => {
      const card = document.createElement("article");
      card.className = "solution-card";
      card.setAttribute("role", "listitem");
      card.tabIndex = 0;
      card.dataset.id = s.id;

      card.innerHTML = `
        <div class="card-top">
          <span class="card-day">Day ${String(s.day).padStart(2, "0")}</span>
          <span class="card-part">Part ${s.part}</span>
        </div>
        <div class="card-meta">
          <span>
            <iconify-icon icon="mdi:calendar" width="14"></iconify-icon>
            ${s.year}
          </span>
        </div>
        <div class="lang-pill">
          <iconify-icon icon="${s.languageIcon}" width="16"></iconify-icon>
          ${s.languageLabel}
        </div>
      `;

      card.addEventListener("click", () => openSolution(s));
      card.addEventListener("keydown", (e) => {
        if (e.key === "Enter" || e.key === " ") {
          e.preventDefault();
          openSolution(s);
        }
      });

      grid.appendChild(card);
    });
  }

  function refresh() {
    renderCards(getFiltered());
  }

  // ─── Modal / Solution viewer ─────────────────────────────
  async function openSolution(s) {
    currentSolution = s;
    modalTitle.textContent = s.title;
    modalMeta.innerHTML = `
      <span>${s.year}</span>
      <span>·</span>
      <span>Day ${s.day}</span>
      <span>·</span>
      <span>Part ${s.part}</span>
    `;

    modalLang.innerHTML = `
      <iconify-icon icon="${s.languageIcon}" width="18"></iconify-icon>
      <span>${s.languageLabel}</span>
    `;

    // Input instructions
    const help = INPUT_HELP[s.inputConvention] || INPUT_HELP.default;
    inputHelp.innerHTML = `
      <p style="margin-bottom:0.5rem;color:var(--text-secondary);font-size:0.9rem;">
        <strong>${help.title}</strong>
      </p>
      <ol>
        ${help.steps.map((step) => `<li>${step}</li>`).join("")}
      </ol>
      <p style="margin-top:0.75rem;font-size:0.85rem;color:var(--text-muted);">
        ${help.note}
      </p>
    `;

    // Links
    githubLink.href = `${REPO.url}/blob/main/${s.githubPath}`;
    aocLink.href = s.aocUrl;

    // Load code
    codeBlock.textContent = "Loading…";
    codeBlock.className = `language-${s.language === "javascript" ? "javascript" : s.language}`;
    modal.classList.remove("hidden");
    document.body.style.overflow = "hidden";

    try {
      // Prefer local file, fall back to GitHub raw
      let text;
      try {
        const res = await fetch(s.file);
        if (!res.ok) throw new Error("local miss");
        text = await res.text();
      } catch {
        const res = await fetch(REPO.rawBase + s.githubPath);
        if (!res.ok) throw new Error("Could not load source");
        text = await res.text();
      }

      currentCode = text;
      codeBlock.textContent = text;
      hljs.highlightElement(codeBlock);
    } catch (err) {
      codeBlock.textContent = `// Failed to load solution source.\n// ${err.message}\n// Try viewing on GitHub instead.`;
      currentCode = "";
    }
  }

  function closeModal() {
    modal.classList.add("hidden");
    document.body.style.overflow = "";
    currentSolution = null;
    currentCode = "";
  }

  closeModalBtn.addEventListener("click", closeModal);
  modal.addEventListener("click", (e) => {
    if (e.target === modal) closeModal();
  });
  document.addEventListener("keydown", (e) => {
    if (e.key === "Escape" && !modal.classList.contains("hidden")) closeModal();
  });

  // ─── Copy ────────────────────────────────────────────────
  function showToast(msg, type = "success") {
    let toast = $(".toast");
    if (!toast) {
      toast = document.createElement("div");
      toast.className = "toast";
      document.body.appendChild(toast);
    }
    toast.innerHTML = `<iconify-icon icon="mdi:check-circle" width="18"></iconify-icon> ${msg}`;
    toast.className = `toast ${type} show`;
    setTimeout(() => toast.classList.remove("show"), 2200);
  }

  copyBtn.addEventListener("click", async () => {
    if (!currentCode) return;
    try {
      await navigator.clipboard.writeText(currentCode);
      showToast("Code copied to clipboard");
      copyBtn.querySelector("span").textContent = "Copied!";
      setTimeout(() => {
        copyBtn.querySelector("span").textContent = "Copy Code";
      }, 1800);
    } catch {
      showToast("Copy failed — select manually", "error");
    }
  });

  // ─── Events ──────────────────────────────────────────────
  searchInput.addEventListener("input", refresh);
  yearFilter.addEventListener("change", refresh);
  langFilter.addEventListener("change", refresh);
  partFilter.addEventListener("change", refresh);

  resetBtn.addEventListener("click", () => {
    searchInput.value = "";
    yearFilter.value = "all";
    langFilter.value = "all";
    partFilter.value = "all";
    refresh();
  });

  // Footer year
  const yearEl = $("#year-now");
  if (yearEl) yearEl.textContent = new Date().getFullYear();

  // ─── Init ────────────────────────────────────────────────
  populateFilters();
  computeStats();
  refresh();
})();
