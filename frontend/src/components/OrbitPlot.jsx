// src/components/OrbitPlot.jsx
import Plot from 'react-plotly.js';

function OrbitPlot({ trajectory, params }) {
    if (!trajectory?.points?.length) return null;

    const { points, orbit_type } = trajectory;

    const x = points.map(p => p.x);
    const y = points.map(p => p.y);
    const r = points.map(p => p.r);
    const xStart = x[0];
    const yStart = y[0];

    const rMaxPlot = Math.max(...r);

    const isBound = orbit_type === 'bound';

    // Event horizon circle
    const rs = 2 * params.M;
    const theta = Array.from({ length: 60 }, (_, i) => (2 * Math.PI * i) / 59);
    const horizonX = theta.map(t => rs * Math.cos(t));
    const horizonY = theta.map(t => rs * Math.sin(t));

    // Perihelion markers
    const perihelia = trajectory.precession?.perihelia || [];
    const periX = perihelia.map(p => p.r * Math.cos(p.phi));
    const periY = perihelia.map(p => p.r * Math.sin(p.phi));

    return (
        <Plot
            data={[
                {
                    x: horizonX,
                    y: horizonY,
                    type: 'scatter',
                    mode: 'lines',
                    fill: 'toself',
                    fillcolor: '#000',
                    line: { color: '#f80', width: 2 },
                    name: 'Horizon'
                },
                {
                    x: x,
                    y: y,
                    type: 'scatter',
                    mode: 'lines',
                    line: { color: '#0af', width: 1.5 },
                    name: 'Orbit'
                },
                {
                    x: [x[0]],
                    y: [y[0]],
                    type: 'scatter',
                    mode: 'markers',
                    marker: { color: '#0f0', size: 8 },
                    name: 'Start'
                },
                ...(periX.length > 0 ? [{
                    x: periX,
                    y: periY,
                    type: 'scatter',
                    mode: 'markers',
                    marker: { color: '#f0f', size: 5, symbol: 'diamond' },
                    name: 'Perihelia'
                }] : [])
            ]}
            layout={{
                title: { text: `Orbit (${orbit_type})`, font: { size: 14, color: '#fff' } },
                xaxis: {
                    title: { text: 'x [M]', font : { size: 12, color: '#ccc' } },
                    scaleanchor: 'y',
                    gridcolor: '#222',
                    color: '#888',
                    range: isBound ? [-1.05 * rMaxPlot, 1.05 * rMaxPlot] : [-1.15 * xStart, 1.15 * xStart]
                },
                yaxis: {
                    title: { text: 'y [M]', font: { size: 12, color: '#ccc' } },
                    gridcolor: '#222',
                    color: '#888',
                    range: isBound ? [-1.05 * rMaxPlot, 1.05 * rMaxPlot] : [-1.15 * xStart, 1.15 * xStart]
                },
                paper_bgcolor: '#111',
                plot_bgcolor: '#111',
                font: { color: '#888' },
                showlegend: true,
                legend: { x: 0.02, y: 0.98, bgcolor: 'rgba(0,0,0,0.5)', font: { size: 9 } },
                autosize: true,
                margin: { l: 50, r: 20, t: 40, b: 40 }
            }}
            useResizeHandler={true}
            style={{ width: '100%', height: '100%' }}
            config={{ displayModeBar: false }}
        />
    );
}

export default OrbitPlot;