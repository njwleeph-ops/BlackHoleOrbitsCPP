import Plot from 'react-plotly.js';

function BifurcationPlot({ data }) {
    if (!data) return null;

    const { stable, unstable, L_isco, r_isco } = data;

    return (
        <Plot
            data={[
                // Stable branch (centers)
                {
                    x: stable.map(pt => pt.L),
                    y: stable.map(pt => pt.r),
                    type: 'scatter',
                    mode: 'lines',
                    line: { color: '#0f8', width: 2 },
                    name: 'Stable (center)'
                },
                // Unstable branch (saddles)
                {
                    x: unstable.map(pt => pt.L),
                    y: unstable.map(pt => pt.r),
                    type: 'scatter',
                    mode: 'lines',
                    line: { color: '#f44', width: 2, dash: 'dash' },
                    name: 'Unstable (saddle)'
                },
                // ISCO point
                {
                    x: [L_isco],
                    y: [r_isco],
                    type: 'scatter',
                    mode: 'markers',
                    marker: {
                        color: '#fff',
                        size: 12,
                        symbol: 'star',
                        line: { color: '#000', width: 1 }
                    },
                    name: `ISCO (L=${L_isco.toFixed(2)}, r=${r_isco.toFixed(1)})`
                }
            ]}
            layout={{
                title: {
                    text: 'Bifurcation Diagram: Circular Orbits',
                    font: { size: 16, color: '#fff' }
                },
                xaxis: {
                    title: { text: 'L [M]', font: { size: 12 } },
                    gridcolor: '#222',
                    zerolinecolor: '#444',
                    color: '#888',
                    range: [3.0, 6.0]
                },
                yaxis: {
                    title: { text: 'r* [M]', font: { size: 12 } },
                    gridcolor: '#222',
                    zerolinecolor: '#444',
                    color: '#888',
                    range: [0, 50]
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
                margin: { l: 55, r: 20, t: 40, b: 50 }
            }}
            useResizeHandler={true}
            style={{ width: '100%', height: '100%' }}
            config={{ displayModeBar: false }}
        />
    );
}

export default BifurcationPlot;