// Node-RED function node "AQI + split" (7 outputs)
// Outputs: 1 PM2.5, 2 PM10, 3 Gas, 4 Temp, 5 Humidity, 6 AQI text, 7 Alert
// India NAQI (CPCB) PM2.5 breakpoints: [Clo, Chi, Ilo, Ihi, category]
const p = msg.payload;
const bp = [
  [0,   30,  0,   50,  'Good'],
  [30,  60,  50,  100, 'Satisfactory'],
  [60,  90,  100, 200, 'Moderate'],
  [90,  120, 200, 300, 'Poor'],
  [120, 250, 300, 400, 'Very Poor'],
  [250, 500, 400, 500, 'Severe']
];
const c = Math.min(p.pm25, 500);
const r = bp.find(b => c <= b[1]) || bp[5];
// AQI = (Ihi - Ilo)/(Chi - Clo) * (C - Clo) + Ilo
const aqi = Math.round(((r[3] - r[2]) / (r[1] - r[0])) * (c - r[0]) + r[2]);

let alertMsg = null;
const now = Date.now();
const last = context.get('last') || 0;
// Alert when PM2.5 > 100 or gas > 250, at most once every 15 minutes
if ((p.pm25 > 100 || p.gas > 250) && now - last > 900000) {
  context.set('last', now);
  alertMsg = { payload: '⚠️ Air Quality Alert: PM2.5=' + p.pm25 + ' Gas=' + p.gas +
               ' AQI=' + aqi + ' (' + r[4] + ')' };
}
return [
  { payload: p.pm25 }, { payload: p.pm10 }, { payload: p.gas },
  { payload: p.temp }, { payload: p.hum },
  { payload: 'AQI ' + aqi + ' - ' + r[4] },
  alertMsg
];
