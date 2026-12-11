(function () {
  const STUDENT = {
    name: "Sandesh Pawar",
    rollNo: "621",
    usn: "01FE25BCS344",
    semester: "3rd Semester (III)",
    pageId: "621_SandeshPawar",
    course: "Design and Analysis of Algorithms / Algorithms Lab"
  };

  const THEORY_LINKS = [
    { title: "Theory Hub (Overview)", path: "theory/index.html", code: "Hub" },
    { title: "i. Master Theorem", path: "theory/master-theorem.html", code: "A.i" },
    { title: "ii.a Strassen's Matrix", path: "theory/strassen.html", code: "A.ii.a" },
    { title: "ii.b Combinatorial Objects", path: "theory/combinatorial.html", code: "A.ii.b" },
    { title: "ii.c Topological Sort (DFS)", path: "theory/topological-sort.html", code: "A.ii.c" },
    { title: "iii.a Skip Lists", path: "theory/skip-lists.html", code: "A.iii" },
    { title: "iv.a Boyer–Moore Matching", path: "theory/boyer-moore.html", code: "A.iv" },
    { title: "v.a TSP Branch & Bound", path: "theory/tsp-branch-and-bound.html", code: "A.v" }
  ];

  const LAB_LINKS = [
    { title: "Lab Hub (Overview)", path: "lab/index.html", code: "Hub" },
    { title: "1.a Strassen vs Conventional", path: "lab/strassen.html", code: "Lab 1a" },
    { title: "1.b Combinatorial Objects", path: "lab/combinatorial.html", code: "Lab 1b" },
    { title: "1.c Topological Sort (DFS)", path: "lab/topological-sort.html", code: "Lab 1c" },
    { title: "2. Skip Lists vs AVL Tree", path: "lab/skip-lists.html", code: "Lab 2" },
    { title: "3. Boyer–Moore vs Brute Force", path: "lab/boyer-moore.html", code: "Lab 3" },
    { title: "4. TSP Branch & Bound", path: "lab/tsp-branch-and-bound.html", code: "Lab 4" }
  ];

  const root = document.documentElement.getAttribute("data-root") || "./";
  const current = document.documentElement.getAttribute("data-page") || "index.html";
  const savedTheme = localStorage.getItem("sp_daa_theme") || "light";
  document.documentElement.setAttribute("data-theme", savedTheme);

  function renderHeader() {
    const header = document.getElementById("siteHeader");
    if (!header) return;

    const isTheory = current.startsWith("theory/");
    const isLab = current.startsWith("lab/");
    const isHome = current === "index.html";

    const buildMenu = (items) =>
      items
        .map((it) => {
          const active = it.path === current ? " class=\"active\"" : "";
          return `<a href="${root}${it.path}"${active}><span>${it.title}</span><small class="muted">${it.code}</small></a>`;
        })
        .join("");

    header.innerHTML = `
      <div class="header-inner">
        <a class="logo-link" href="${root}index.html">
          <span class="logo-mark">SP</span>
          <span class="logo-meta">
            <span>${STUDENT.name}</span>
            <small>${STUDENT.pageId} &middot; ${STUDENT.usn}</small>
          </span>
        </a>

        <nav class="top-nav" id="topNav">
          <div class="nav-item">
            <a class="nav-btn${isHome ? " active" : ""}" href="${root}index.html">Home &amp; About</a>
          </div>
          <div class="nav-item">
            <a class="nav-btn${isTheory ? " active" : ""}" href="${root}theory/index.html">Part A: Theory &#9662;</a>
            <div class="dropdown-menu">${buildMenu(THEORY_LINKS)}</div>
          </div>
          <div class="nav-item">
            <a class="nav-btn${isLab ? " active" : ""}" href="${root}lab/index.html">Part B: Lab (C++) &#9662;</a>
            <div class="dropdown-menu">${buildMenu(LAB_LINKS)}</div>
          </div>
        </nav>

        <div class="header-actions">
          <button class="action-btn" id="themeBtn">${savedTheme === "dark" ? "Light Theme" : "Dark Theme"}</button>
          <button class="mobile-toggle" id="mobileNavBtn" aria-label="Toggle navigation">&#9776;</button>
        </div>
      </div>
    `;

    document.getElementById("themeBtn").addEventListener("click", () => {
      const next = document.documentElement.getAttribute("data-theme") === "dark" ? "light" : "dark";
      document.documentElement.setAttribute("data-theme", next);
      localStorage.setItem("sp_daa_theme", next);
      document.getElementById("themeBtn").textContent = next === "dark" ? "Light Theme" : "Dark Theme";
      window.dispatchEvent(new Event("themechange"));
    });

    document.getElementById("mobileNavBtn").addEventListener("click", () => {
      document.getElementById("topNav").classList.toggle("open");
    });
  }

  function renderFooter() {
    const footer = document.getElementById("siteFooter");
    if (!footer) return;
    footer.innerHTML = `
      <strong>${STUDENT.name}</strong> &middot; Roll No. ${STUDENT.rollNo} &middot; USN: ${STUDENT.usn} &middot; ${STUDENT.semester}
      <br />
      <span>${STUDENT.course} — Self-Learning Portfolio (${STUDENT.pageId})</span>
    `;
  }

  function initCopy() {
    document.querySelectorAll(".code-box").forEach((box) => {
      const btn = box.querySelector(".copy-btn");
      const pre = box.querySelector("pre");
      if (!btn || !pre) return;
      btn.addEventListener("click", async () => {
        try {
          await navigator.clipboard.writeText(pre.textContent);
          btn.textContent = "Copied!";
          setTimeout(() => (btn.textContent = "Copy"), 1300);
        } catch (e) {}
      });
    });
  }

  document.addEventListener("DOMContentLoaded", () => {
    renderHeader();
    renderFooter();
    initCopy();
  });
})();
