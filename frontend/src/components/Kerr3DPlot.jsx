// src/components/Kerr3DPlot.jsx
import Plot from 'react-plotly.js';

export default function Kerr3DPlot({ trajectory, params }) {
    if (!trajectory?.points?.length) {
        return <div className="plot-placeholder">Run simulation to see 3D orbit</div>;
    }

    const orbitType = trajectory.orbit_type;
    const isUnbound = orbitType === 'unbound';

    const points = trajectory.points;
    const x = points.map(p => p.x);
    const y = points.map(p => p.y);
    const z = points.map(p => p.z);

    // Create final point to show where trajectory ends
    const xLast = x[x.length - 1];
    const yLast = y[y.length - 1];
    const zLast = z[z.length - 1];

    const rPlot = points.map(p => p.r);

    const rPlotMax = trajectory.r_max;
    const rPlotStart = rPlot[0];

    // Color by proper time
    const tau = points.map(p => p.tau);

    // Create horizon sphere
    const horizon = trajectory.horizon || 1.0;
    const nPhi = 30;
    const nTheta = 20;
    const horizonX = [], horizonY = [], horizonZ = [];

    for (let i = 0; i <= nTheta; i++) {
        const theta = (i / nTheta) * Math.PI;
        const row_x = [], row_y = [], row_z = [];
        for (let j = 0; j <= nPhi; j++) {
            const phi = (j / nPhi) * 2 * Math.PI;
            row_x.push(horizon * Math.sin(theta) * Math.cos(phi));
            row_y.push(horizon * Math.sin(theta) * Math.sin(phi));
            row_z.push(horizon * Math.cos(theta));
        }
        horizonX.push(row_x);
        horizonY.push(row_y);
        horizonZ.push(row_z);
    }

    // Create ergosphere (oblate)
    const ergoEq = trajectory.ergosphere_equator || horizon * 1.5;
    const ergoPole = trajectory.ergosphere_pole || horizon;
    const ergoX = [], ergoY = [], ergoZ = [];

    for (let i = 0; i <= nTheta; i++) {
        const theta = (i / nTheta) * Math.PI;
        const row_x = [], row_y = [], row_z = [];
        // Interpolate radius between pole and equator
        const r_ergo = ergoPole + (ergoEq - ergoPole) * Math.sin(theta);
        for (let j = 0; j <= nPhi; j++) {
            const phi = (j / nPhi) * 2 * Math.PI;
            row_x.push(r_ergo * Math.sin(theta) * Math.cos(phi));
            row_y.push(r_ergo * Math.sin(theta) * Math.sin(phi));
            row_z.push(r_ergo * Math.cos(theta));
        }
        ergoX.push(row_x);
        ergoY.push(row_y);
        ergoZ.push(row_z);
    }

    const data = [
        // Orbit trajectory
        {
            type: 'scatter3d',
            mode: 'lines',
            x, y, z,
            line: {
                color: tau,
                colorscale: 'Viridis',
                width: 3
            },
            name: 'Orbit',
            hovertemplate: 'x: %{x:.2f}<br>y: %{y:.2f}<br>z: %{z:.2f}<extra></extra>'
        },
        // Event horizon
        {
            type: 'surface',
            x: horizonX,
            y: horizonY,
            z: horizonZ,
            colorscale: [[0, 'black'], [1, 'black']],
            showscale: false,
            opacity: 0.9,
            name: 'Horizon'
        },
        // Ergosphere
        {
            type: 'surface',
            x: ergoX,
            y: ergoY,
            z: ergoZ,
            colorscale: [[0, 'rgba(100,0,150,0.3)'], [1, 'rgba(100,0,150,0.3)']],
            showscale: false,
            opacity: 0.2,
            name: 'Ergosphere'
        },
        // Starting point
        {
            type: 'scatter3d',
            mode: 'markers',
            x: [x[0]],
            y: [y[0]],
            z: [z[0]],
            marker: { color: '#00ff00', size: 6 },
            name: 'Start'
        },
        // End point only shows for Plunge/Bounded
        {
            type: 'scatter3d',
            mode: 'markers',
            x: [xLast],
            y: [yLast],
            z: [zLast],
            marker: { color: 'red', size: 6 },
            name: 'End'
        }
    ];

    const layout = {
        title: `Kerr Orbit (a=${params?.a || '?'}, Q=${params?.Q || '?'})`,
        scene: {
            xaxis: { 
                title: 'x [M]',
                range: isUnbound ? [-2 * rPlotStart, 2 * rPlotStart] : [-1.05 * rPlotMax, 1.05 * rPlotMax] 
            },
            yaxis: { 
                title: 'y [M]',
                range: isUnbound ? [-2 * rPlotStart, 2 * rPlotStart] : [-1.05 * rPlotMax, 1.05 * rPlotMax] 
            },
            zaxis: { 
                title: 'z [M]',
                range: isUnbound ? [-2 * rPlotStart, 2 * rPlotStart] : [-1.05 * rPlotMax, 1.05 * rPlotMax] 
            },
            aspectmode: 'data',
            camera: {
                eye: { x: 1.5, y: 1.5, z: 1.0 }
            }
        },
        paper_bgcolor: '#1a1a2e',
        plot_bgcolor: '#1a1a2e',
        font: { color: '#e0e0e0' },
        showlegend: true,
        legend: { x: 0, y: 1 },
        margin: { l: 0, r: 0, t: 40, b: 0 }
    };

    return (
        <Plot
            data={data}
            layout={layout}
            style={{ width: '100%', height: '100%' }}
            config={{ responsive: true }}
        />
    );
}