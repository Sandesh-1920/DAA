// Lightweight Canvas line-chart renderer for Running Time vs. Input Size observations
window.renderBenchmarkChart = function (canvasId, config) {
  const canvas = document.getElementById(canvasId);
  if (!canvas) return;

  const draw = () => {
    const dpr = window.devicePixelRatio || 1;
    const width = Math.max(280, canvas.parentElement.clientWidth - 32);
    const height = 300;
    canvas.width = width * dpr;
    canvas.height = height * dpr;
    canvas.style.width = width + "px";
    canvas.style.height = height + "px";

    const ctx = canvas.getContext("2d");
    ctx.scale(dpr, dpr);

    const dark = document.documentElement.getAttribute("data-theme") === "dark";
    const bg = dark ? "#252525" : "#ffffff";
    const grid = dark ? "#545454" : "#CFCFCF";
    const ink = dark ? "#efefef" : "#252525";
    const muted = dark ? "#CFCFCF" : "#545454";

    ctx.fillStyle = bg;
    ctx.fillRect(0, 0, width, height);

    const pad = { top: 34, right: 24, bottom: 48, left: 66 };
    const plotW = Math.max(120, width - pad.left - pad.right);
    const plotH = height - pad.top - pad.bottom;

    let maxVal = 0;
    config.series.forEach((s) => s.data.forEach((v) => { if (v > maxVal) maxVal = v; }));
    maxVal = (maxVal || 1) * 1.12;

    const ticks = 5;
    ctx.font = "11.5px system-ui, sans-serif";
    ctx.textAlign = "right";
    ctx.textBaseline = "middle";
    for (let i = 0; i <= ticks; i++) {
      const val = (maxVal / ticks) * i;
      const y = pad.top + plotH - (val / maxVal) * plotH;
      ctx.strokeStyle = grid;
      ctx.lineWidth = 1;
      ctx.beginPath();
      ctx.moveTo(pad.left, y);
      ctx.lineTo(pad.left + plotW, y);
      ctx.stroke();

      ctx.fillStyle = muted;
      const lbl = val >= 100 ? val.toFixed(0) : val >= 10 ? val.toFixed(1) : val.toFixed(2);
      ctx.fillText(lbl, pad.left - 8, y);
    }

    const labels = config.labels;
    const stepX = labels.length > 1 ? plotW / (labels.length - 1) : plotW;
    ctx.textAlign = "center";
    ctx.textBaseline = "top";
    labels.forEach((lbl, idx) => {
      const x = pad.left + (labels.length > 1 ? idx * stepX : plotW / 2);
      ctx.fillStyle = muted;
      ctx.fillText(String(lbl), x, pad.top + plotH + 10);
    });

    ctx.fillStyle = ink;
    ctx.font = "600 12px system-ui, sans-serif";
    ctx.fillText(config.xLabel || "Input Size", pad.left + plotW / 2, height - 16);

    ctx.save();
    ctx.translate(16, pad.top + plotH / 2);
    ctx.rotate(-Math.PI / 2);
    ctx.textAlign = "center";
    ctx.fillText(config.yLabel || "Time (ms)", 0, 0);
    ctx.restore();

    // Ink wash color grading palette (#252525, #7D7D7D, #545454, #CFCFCF)
    const palette = dark
      ? ["#CFCFCF", "#7D7D7D", "#9E9E9E", "#545454"]
      : ["#252525", "#7D7D7D", "#545454", "#A3A3A3"];
    config.series.forEach((s, sIdx) => {
      const color = palette[sIdx % palette.length];
      ctx.strokeStyle = color;
      ctx.lineWidth = sIdx === 0 ? 2.8 : 2.4;
      ctx.setLineDash(sIdx % 2 === 1 ? [6, 4] : []);
      ctx.beginPath();
      s.data.forEach((val, idx) => {
        const x = pad.left + (labels.length > 1 ? idx * stepX : plotW / 2);
        const y = pad.top + plotH - (val / maxVal) * plotH;
        if (idx === 0) ctx.moveTo(x, y);
        else ctx.lineTo(x, y);
      });
      ctx.stroke();
      ctx.setLineDash([]);

      s.data.forEach((val, idx) => {
        const x = pad.left + (labels.length > 1 ? idx * stepX : plotW / 2);
        const y = pad.top + plotH - (val / maxVal) * plotH;
        ctx.fillStyle = sIdx === 0 ? color : bg;
        ctx.beginPath();
        ctx.arc(x, y, 4.5, 0, Math.PI * 2);
        ctx.fill();
        ctx.strokeStyle = color;
        ctx.lineWidth = 2.2;
        ctx.stroke();
      });
    });

    let lx = pad.left + plotW;
    ctx.font = "600 12px system-ui, sans-serif";
    ctx.textBaseline = "middle";
    for (let i = config.series.length - 1; i >= 0; i--) {
      const s = config.series[i];
      const color = palette[i % palette.length];
      const w = ctx.measureText(s.name).width;
      lx -= w;
      ctx.fillStyle = ink;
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
