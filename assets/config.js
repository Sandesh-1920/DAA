// Editable default student portfolio metadata (persists customizations in localStorage)
window.PORTFOLIO_DEFAULTS = {
  rollNoName: "RollNo_Name",
  studentName: "Student Name",
  rollNo: "Roll No",
  course: "Design and Analysis of Algorithms / Algorithms Lab",
  semester: "III",
  institute: "Department of Computer Science & Engineering",
  codeRepoUrl: "../cpp/"
};

window.getPortfolioProfile = function () {
  try {
    const saved = localStorage.getItem("daa_portfolio_profile_v1");
    if (saved) {
      return Object.assign({}, window.PORTFOLIO_DEFAULTS, JSON.parse(saved));
    }
  } catch (e) {}
  return Object.assign({}, window.PORTFOLIO_DEFAULTS);
};

window.savePortfolioProfile = function (data) {
  try {
    localStorage.setItem("daa_portfolio_profile_v1", JSON.stringify(data));
  } catch (e) {}
};
