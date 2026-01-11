// src/components/ComparisonPlot.jsx
import Plot from 'react-plotly.js';

function ComparisonPlot({ trajectory, params }) {
    const { points, keplerian } = trajectory;

    // GR geodesic points
    const grX = points.map(p => p.x);
    const grY = points.map(p => p.y);

    // Keplerian + GR correction points
    const kepX = keplerian.points.map(p => p.x);
    const kepY = keplerian.points.map(p => p.y);

    // Event horizon
    const rs = 2 * params.M;
    const theta = Array.from({ length: 60 }, (_, i) => (2 * Math.PI * i) / 59);
    const horizonX = theta.map(t => rs * Math.cos(t));
    const horizonY = theta.map(t => rs * Math.sin(t));

    return (
        <Plot
            data={[
                // Event horizon
                {
                    x: horizonX,
                    y: horizonY,
                    type: 'scatter',
                    mode: 'lines',
                    fill: 'toself',
                    fillcolor: '#000',
                    line: { color: '#f80', width: 2 },
                    name: 'Event Horizon'
                },
                // GR geodesic
                {
                    x: grX,
                    y: grY,
                    type: 'scatter',
                    mode: 'lines',
                    line: { color: '#0af', width: 1.5 },
                    name: 'GR Geodesic'
                },
                // Keplerian + GR correction
                {
                    x: kepX,
                    y: kepY,
                    type: 'scatter',
                    mode: 'lines',
                    line: { color: '#0f8', width: 1.5, dash: 'dot' },
                    name: 'Kepler + GR Precession'
                },
                // Start point
                {
                    x: [grX[0]],
                    y: [grY[0]],
                    type: 'scatter',
                    mode: 'markers',
                    marker: { color: '#fff', size: 10 },
                    name: 'Start'
                }
            ]}
            layout={{
                title: {
                    text: 'GR Geodesic vs Keplerian Comparison',
                    font: { size: 16, color: '#fff' }
                },
                xaxis: {
                    title: { text: 'x (M)', font: { size: 12 } },
                    scaleanchor: 'y',
                    gridcolor: '#222',
                    zerolinecolor: '#333',
                    color: '#888'
                },
                yaxis: {
                    title: { text: 'y (M)', font: { size: 12 } },
                    gridcolor: '#222',
                    zerolinecolor: '#333',
                    color: '#888'
                },
                paper_bgcolor: '#111',
                plot_bgcolor: '#111',
                font: { color: '#888' },
                showlegend: true,
                legend: {
                    x: 0.02,
                    y: 0.98,
                    bgcolor: 'rgba(0,0,0,0.7)',
                    font: { size: 10 }
                },
                autosize: true,
                margin: { l: 50, r: 20, t: 40, b: 50 },
                annotations: [
                    {
                        x: 0.98,
                        y: 0.02,
                        xref: 'paper',
                        yref: 'paper',
                        text: `Δω/orbit: ${(keplerian.precession_per_orbit * 180 / Math.PI).toFixed(1)}°`,
                        showarrow: false,
                        font: { color: '#0f8', size: 11 },
                        bgcolor: 'rgba(0,0,0,0.7)',
                        borderpad: 4
                    }
                ]
            }}
            useResizeHandler={true}
            style={{ width: '100%', height: '100%' }}
            config={{ displayModeBar: false }}
        />
    );
}

export default ComparisonPlot;