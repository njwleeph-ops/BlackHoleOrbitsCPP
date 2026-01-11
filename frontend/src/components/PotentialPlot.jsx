// src/components/PotentialPlot.jsx
import Plot from 'react-plotly.js';

function PotentialPlot({ potential, params }) {
    if (!potential?.r?.length) return null;

    const { r, V_eff } = potential;
    const E = (params.e * params.e - 1) / 2;

    const V_filtered = V_eff.filter(v => v < 0.5 && v > -0.5);
    const VMin = potential.V_min;
    const VMax = potential.V_max;
    const rMin = potential.r_min;
    const rMax = potential.r_max;
    const rMaxPlot = Math.max(...r);
   

    return (
        <Plot
            data={[
                {
                    x: r,
                    y: V_eff,
                    type: 'scatter',
                    mode: 'lines',
                    name: 'V_eff',
                    line: { color: '#ff0', width: 2 }
                },
                {
                    x: [0, r[r.length - 1]],
                    y: [E, E],
                    type: 'scatter',
                    mode: 'lines',
                    name: `E = ${E.toFixed(4)}`,
                    line: { color: '#f44', width: 2, dash: 'dash' }
                },
                {
                    x: [rMin],
                    y: [VMin],
                    type: 'scatter',
                    mode: 'markers',
                    marker: { color: 'blue', size: 8 },
                    name: `V_min = ${VMin.toFixed(4)}`
                },
                {
                    x: [rMax],
                    y: [VMax],
                    type: 'scatter',
                    mode: 'markers',
                    marker: { color: 'green', size: 8 },
                    name: `V_max = ${VMax.toFixed(4)}`
                }
            ]}
            layout={{
                title: { text: 'Effective Potential', font: { size: 14, color: '#fff' } },
                xaxis: {
                    title: { text: 'r [M]', font: { size: 12, color: '#ccc' } },
                    gridcolor: '#222',
                    color: '#888',
                    range: [0, rMaxPlot]
                },
                yaxis: {
                    title: { text: 'V_eff', font: { size: 12, color: '#ccc' } },
                    gridcolor: '#222',
                    color: '#888',
                    range: [VMin * 1.1, VMax * 1.1]
                },
                paper_bgcolor: '#111',
                plot_bgcolor: '#111',
                font: { color: '#888' },
                showlegend: true,
                legend: { x: 0.6, y: 0.98, bgcolor: 'rgba(0,0,0,0.5)', font: { size: 9 } },
                autosize: true,
                margin: { l: 50, r: 20, t: 40, b: 40 }
            }}
            useResizeHandler={true}
            style={{ width: '100%', height: '100%' }}
            config={{ displayModeBar: false }}
        />
    );
}

export default PotentialPlot;