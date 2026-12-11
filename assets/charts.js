// Zero-dependency responsive Canvas line chart renderer for benchmark observations
window.renderBenchmarkChart = function (canvasId, config) {
  const canvas = document.getElementById(canvasId);
  if (!canvas) return;

  const draw = () => {
    const dpr = window.devicePixelRatio || 1;
    const width = canvas.parentElement.clientWidth - 32;
    const height = 300;
    canvas.width = width * dpr;
    canvas.height = height * dpr;
    canvas.style.width = width + "px";
    canvas.style.height = height + "px";

    const ctx = canvas.getContext("2d");
    ctx.scale(dpr, dpr);

    const isDark = document.documentElement.getAttribute("data-theme") === "dark";
    const bgColor = isDark ? "#111827" : "#ffffff";
    const gridColor = isDark ? "#1e293b" : "#e2e8f0";
    const textColor = isDark ? "#cbd5e1" : "#334155";
    const mutedColor = isDark ? "#94a3b8" : "#64748b";

    ctx.fillStyle = bgColor;
    ctx.fillRect(0, 0, width, height);

    const pad = { top: 34, right: 24, bottom: 48, left: 66 };
    const plotW = Math.max(120, width - pad.left - pad.right);
    const plotH = height - pad.top - pad.bottom;

    const labels = config.labels;
    const series = config.series;
    let maxVal = 0;
    series.forEach((s) => s.data.forEach((v) => { if (v > maxVal) maxVal = v; }));
    if (maxVal === 0) maxVal = 1;
    maxVal *= 1.12;

    // Horizontal grid lines & Y-axis labels
    const ticks = 5;
    ctx.font = "11.5px Inter, system-ui, sans-serif";
    ctx.textAlign = "right";
    ctx.textBaseline = "middle";
    for (let i = 0; i <= ticks; i++) {
      const val = (maxVal / ticks) * i;
      const y = pad.top + plotH - (val / maxVal) * plotH;
      ctx.strokeStyle = gridColor;
      ctx.lineWidth = 1;
      ctx.beginPath();
      ctx.moveTo(pad.left, y);
      ctx.lineTo(pad.left + plotW, y);
      ctx.stroke();

      ctx.fillStyle = mutedColor;
      const label = val >= 100 ? val.toFixed(0) : val >= 10 ? val.toFixed(1) : val.toFixed(2);
      ctx.fillText(label, pad.left - 8, y);
    }

    // X-axis labels
    ctx.textAlign = "center";
    ctx.textBaseline = "top";
    const stepX = labels.length > 1 ? plotW / (labels.length - 1) : plotW;
    labels.forEach((lbl, idx) => {
      const x = pad.left + (labels.length > 1 ? idx * stepX : plotW / 2);
      ctx.fillStyle = mutedColor;
      ctx.fillText(String(lbl), x, pad.top + plotH + 10);
    });

    // Axis titles
    ctx.fillStyle = textColor;
    ctx.font = "600 12px Inter, system-ui, sans-serif";
    ctx.fillText(config.xLabel || "Input Size", pad.left + plotW / 2, height - 16);

    ctx.save();
    ctx.translate(16, pad.top + plotH / 2);
    ctx.rotate(-Math.PI / 2);
    ctx.textAlign = "center";
    ctx.fillText(config.yLabel || "Time (ms)", 0, 0);
    ctx.restore();

    // Draw lines and points
    const colors = ["#2563eb", "#059669", "#d97706", "#dc2626"];
    series.forEach((s, sIdx) => {
      const color = s.color || colors[sIdx % colors.length];
      ctx.strokeStyle = color;
      ctx.lineWidth = 2.6;
      ctx.beginPath();
      s.data.forEach((val, idx) => {
        const x = pad.left + (labels.length > 1 ? idx * stepX : plotW / 2);
        const y = pad.top + plotH - (val / maxVal) * plotH;
        if (idx === 0) ctx.moveTo(x, y);
        else ctx.lineTo(x, y);
      });
      ctx.stroke();

      s.data.forEach((val, idx) => {
        const x = pad.left + (labels.length > 1 ? idx * stepX : plotW / 2);
        const y = pad.top + plotH - (val / maxVal) * plotH;
        ctx.fillStyle = bgColor;
        ctx.beginPath();
        ctx.arc(x, y, 4.5, 0, Math.PI * 2);
        ctx.fill();
        ctx.strokeStyle = color;
        ctx.lineWidth = 2.2;
        ctx.stroke();
      });
    });

    // Legend top-right
    let lx = pad.left + plotW;
    ctx.font = "600 12px Inter, system-ui, sans-serif";
    ctx.textBaseline = "middle";
    for (let i = series.length - 1; i >= 0; i--) {
      const s = series[i];
      const color = s.color || colors[i % colors.length];
      const textW = ctx.measureText(s.name).width;
      lx -= textW;
      ctx.fillStyle = textColor;
      ctx.textAlign = "left";
      ctx.fillText(s.name, lx, 15);
      lx -= 18;
      ctx.fillStyle = color;
      ctx.fillRect(lx, 11, 12, 8);
      lx -= 16;
    }
  };

  draw();
  window.addEventListener("resize", draw);
  window.addEventListener("themechange", draw);
};

window.downloadChartPng = function (canvasId, filename) {
  const canvas = document.getElementById(canvasId);
  if (!canvas) return;
  const link = document.createElement("a");
  link.download = filename || "benchmark-chart.png";
  link.href = canvas.toDataURL("image/png");
  link.click();
};
