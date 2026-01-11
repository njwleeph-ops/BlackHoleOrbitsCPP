// src/components/PhasePortraitPlot.jsx
import Plot from 'react-plotly.js';

function PhasePortraitPlot({ data, params, trajectory }) {
    if (!data?.trajectories?.length) return null;

    const { trajectories } = data;
    const colors = ['#0af', '#0f8', '#ff0', '#f80', '#f0f', '#f44'];

    const traces = trajectories.map((traj, i) => ({
        x: traj.r,
        y: traj.dr,
        type: 'scatter',
        mode: 'markers',
        marker: { color: colors[i % colors.length], size: 2, opacity: 0.4 },
        name: `e=${traj.e.toFixed(3)}`
    }));

    if (trajectory?.points?.length > 0) {
        const pts = trajectory.points;
        // Trajectory line - thick and bright
        traces.push({
            x: pts.map(p => p.r),
            y: pts.map(p => p.dr),
            type: 'scatter',
            mode: 'lines',
            line: { color: '#fff', width: 3 },
            name: 'trajectory'
        });
        // Start point
        traces.push({
            x: [pts[0].r],
            y: [pts[0].dr],
            type: 'scatter',
            mode: 'markers',
            marker: { color: '#0f0', size: 10 },
            name: 'start',
            showlegend: false
        });
    }

    return (
        <Plot
            data={traces}
            layout={{
                title: { text: `Phase Portrait (L=${params.L.toFixed(2)})`, font: { size: 14, color: '#fff' } },
                xaxis: {
                    title: { text: 'r [M]', font: { size: 12, color: '#ccc' } },
                    gridcolor: '#222',
                    color: '#888',
                    range: [0, 100]
                },
                yaxis: {
                    title: { text: 'dr/dτ', font: { size: 12, color: '#ccc' } },
                    gridcolor: '#222',
                    color: '#888'
                },
                paper_bgcolor: '#111',
                plot_bgcolor: '#111',
                font: { color: '#888' },
                showlegend: true,
                legend: { x: 0.98, y: 0.98, bgcolor: 'rgba(0,0,0,0.7)', font: { size: 9 } },
                autosize: true,
                margin: { l: 50, r: 20, t: 40, b: 40 }
            }}
            useResizeHandler={true}
            style={{ width: '100%', height: '100%' }}
            config={{ displayModeBar: false }}
        />
    );
}

export default PhasePortraitPlot;