(function () {
  const NAV_ITEMS = [
    {
      group: "Portfolio Overview",
      items: [
        { title: "Home & Guidelines", path: "index.html", tag: "Start" },
        { title: "Part A: Theory Hub", path: "theory/index.html", tag: "7" },
        { title: "Part B: Lab Hub", path: "lab/index.html", tag: "6" }
      ]
    },
    {
      group: "Part A — Theory",
      items: [
        { title: "i. Master Theorem", path: "theory/master-theorem.html", tag: "A.i" },
        { title: "ii.a Strassen's Matrix", path: "theory/strassen.html", tag: "A.ii.a" },
        { title: "ii.b Combinatorial Objects", path: "theory/combinatorial.html", tag: "A.ii.b" },
        { title: "ii.c Topological Sort (DFS)", path: "theory/topological-sort.html", tag: "A.ii.c" },
        { title: "iii.a Skip Lists", path: "theory/skip-lists.html", tag: "A.iii" },
        { title: "iv.a Boyer–Moore Matching", path: "theory/boyer-moore.html", tag: "A.iv" },
        { title: "v.a TSP Branch & Bound", path: "theory/tsp-branch-and-bound.html", tag: "A.v" }
      ]
    },
    {
      group: "Part B — Lab (C++)",
      items: [
        { title: "1.a Strassen vs Conventional", path: "lab/strassen.html", tag: "Lab 1a" },
        { title: "1.b Combinatorial Objects", path: "lab/combinatorial.html", tag: "Lab 1b" },
        { title: "1.c Topological Sort (DFS)", path: "lab/topological-sort.html", tag: "Lab 1c" },
        { title: "2. Skip Lists vs AVL Tree", path: "lab/skip-lists.html", tag: "Lab 2" },
        { title: "3. Boyer–Moore vs Brute Force", path: "lab/boyer-moore.html", tag: "Lab 3" },
        { title: "4. TSP Branch & Bound", path: "lab/tsp-branch-and-bound.html", tag: "Lab 4" }
      ]
    }
  ];

  // Determine relative root prefix ("./" or "../")
  const rootPrefix = document.documentElement.getAttribute("data-root") || "./";
  const currentRel = document.documentElement.getAttribute("data-page") || "index.html";

  // Theme initialization
  const savedTheme = localStorage.getItem("daa_theme") || "light";
  document.documentElement.setAttribute("data-theme", savedTheme);

  function applyProfile() {
    const profile = window.getPortfolioProfile();
    document.querySelectorAll("[data-profile='rollNoName']").forEach((el) => {
      el.textContent = profile.rollNoName;
    });
    document.querySelectorAll("[data-profile='studentName']").forEach((el) => {
      el.textContent = profile.studentName;
    });
    document.querySelectorAll("[data-profile='institute']").forEach((el) => {
      el.textContent = profile.institute;
    });
    document.querySelectorAll("[data-profile-link='codeRepo']").forEach((el) => {
      const file = el.getAttribute("data-file") || "";
      if (profile.codeRepoUrl && !profile.codeRepoUrl.startsWith("..")) {
        const sep = profile.codeRepoUrl.endsWith("/") ? "" : "/";
        el.href = profile.codeRepoUrl + sep + file;
      } else {
        el.href = rootPrefix + "cpp/" + file;
      }
    });
  }

  function buildSidebar() {
    const sidebar = document.getElementById("sidebar");
    if (!sidebar) return;

    const profile = window.getPortfolioProfile();
    let html = `
      <div class="brand">
        <div class="brand-badge">DAA</div>
        <div>
          <div class="brand-title">Algorithms Portfolio</div>
          <div class="brand-sub" data-profile="rollNoName">${profile.rollNoName}</div>
        </div>
      </div>
      <input type="search" id="navSearch" class="nav-search" placeholder="Filter topics..." aria-label="Filter topics" />
      <div id="navList">
    `;

    NAV_ITEMS.forEach((grp) => {
      html += `<div class="nav-group"><div class="nav-group-label">${grp.group}</div>`;
      grp.items.forEach((item) => {
        const isActive = item.path === currentRel ? " active" : "";
        html += `<a class="nav-link${isActive}" href="${rootPrefix}${item.path}" data-title="${item.title.toLowerCase()}">
          <span>${item.title}</span>
          <span class="nav-tag">${item.tag}</span>
        </a>`;
      });
      html += `</div>`;
    });

    html += `</div>`;
    sidebar.innerHTML = html;

    const searchInput = document.getElementById("navSearch");
    searchInput.addEventListener("input", () => {
      const q = searchInput.value.trim().toLowerCase();
      sidebar.querySelectorAll(".nav-link").forEach((a) => {
        a.style.display = a.getAttribute("data-title").includes(q) ? "flex" : "none";
      });
    });
  }

  function buildTopbar() {
    const topbar = document.getElementById("topbar");
    if (!topbar) return;
    const pageTitle = document.title.split("|")[0].trim();

    topbar.innerHTML = `
      <div class="topbar-left">
        <button class="menu-btn" id="menuToggle" aria-label="Toggle Menu">&#9776;</button>
        <div class="breadcrumb">
          <span data-profile="rollNoName">RollNo_Name</span> / <strong>${pageTitle}</strong>
        </div>
      </div>
      <div class="topbar-actions">
        <button class="btn" id="editProfileBtn" title="Edit RollNo_Name & Repo Link">Customize Profile</button>
        <button class="btn" id="themeToggle" title="Toggle Dark/Light Theme">${savedTheme === "dark" ? "Light Mode" : "Dark Mode"}</button>
      </div>
    `;

    document.getElementById("menuToggle").addEventListener("click", () => {
      document.getElementById("sidebar").classList.toggle("open");
    });

    document.getElementById("themeToggle").addEventListener("click", () => {
      const next = document.documentElement.getAttribute("data-theme") === "dark" ? "light" : "dark";
      document.documentElement.setAttribute("data-theme", next);
      localStorage.setItem("daa_theme", next);
      document.getElementById("themeToggle").textContent = next === "dark" ? "Light Mode" : "Dark Mode";
      window.dispatchEvent(new Event("themechange"));
    });

    document.getElementById("editProfileBtn").addEventListener("click", openProfileModal);
  }

  function buildModal() {
    const modal = document.createElement("div");
    modal.className = "modal-backdrop";
    modal.id = "profileModal";
    modal.innerHTML = `
      <div class="modal" role="dialog" aria-modal="true" aria-labelledby="modalTitle">
        <h2 id="modalTitle" style="margin-top:0">Customize Portfolio Identity</h2>
        <p class="muted" style="font-size:13px">Set your <code>RollNo_Name</code> and optional GitHub/Google Drive link for source code buttons. Saved locally in your browser.</p>
        <div class="form-row">
          <label for="inpRollName">Page Title (RollNo_Name)</label>
          <input id="inpRollName" type="text" placeholder="e.g. 24CS042_AaravSharma" />
        </div>
        <div class="form-row">
          <label for="inpStudentName">Student Full Name</label>
          <input id="inpStudentName" type="text" placeholder="e.g. Aarav Sharma" />
        </div>
        <div class="form-row">
          <label for="inpInstitute">Department / Institute</label>
          <input id="inpInstitute" type="text" />
        </div>
        <div class="form-row">
          <label for="inpRepo">Source Code Folder URL (GitHub / Drive, or leave default ../cpp/)</label>
          <input id="inpRepo" type="text" />
        </div>
        <div style="display:flex; justify-content:flex-end; gap:8px; margin-top:16px">
          <button class="btn" id="closeModalBtn">Cancel</button>
          <button class="btn btn-primary" id="saveProfileBtn">Save Profile</button>
        </div>
      </div>
    `;
    document.body.appendChild(modal);

    document.getElementById("closeModalBtn").addEventListener("click", () => {
      modal.classList.remove("open");
    });
    modal.addEventListener("click", (e) => {
      if (e.target === modal) modal.classList.remove("open");
    });
    document.getElementById("saveProfileBtn").addEventListener("click", () => {
      const updated = {
        rollNoName: document.getElementById("inpRollName").value.trim() || "RollNo_Name",
        studentName: document.getElementById("inpStudentName").value.trim() || "Student Name",
        institute: document.getElementById("inpInstitute").value.trim() || "Department of Computer Science & Engineering",
        codeRepoUrl: document.getElementById("inpRepo").value.trim() || "../cpp/",
        course: "Design and Analysis of Algorithms / Algorithms Lab",
        semester: "III"
      };
      window.savePortfolioProfile(updated);
      applyProfile();
      modal.classList.remove("open");
    });
  }

  function openProfileModal() {
    const p = window.getPortfolioProfile();
    document.getElementById("inpRollName").value = p.rollNoName;
    document.getElementById("inpStudentName").value = p.studentName;
    document.getElementById("inpInstitute").value = p.institute;
    document.getElementById("inpRepo").value = p.codeRepoUrl;
    document.getElementById("profileModal").classList.add("open");
  }

  function initCopyButtons() {
    document.querySelectorAll(".code-wrap").forEach((wrap) => {
      const btn = wrap.querySelector(".copy-btn");
      const code = wrap.querySelector("pre");
      if (!btn || !code) return;
      btn.addEventListener("click", async () => {
        try {
          await navigator.clipboard.writeText(code.textContent);
          const orig = btn.textContent;
          btn.textContent = "Copied!";
          setTimeout(() => (btn.textContent = orig), 1400);
        } catch (e) {}
      });
    });
  }

  document.addEventListener("DOMContentLoaded", () => {
    buildSidebar();
    buildTopbar();
    buildModal();
    applyProfile();
    initCopyButtons();
  });
})();
