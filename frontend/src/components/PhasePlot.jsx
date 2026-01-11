// src/components/PhasePlot.jsx
import Plot from 'react-plotly.js';
import { useState } from 'react';

function PhasePlot({ trajectory }) {
    const [mode, setMode] = useState('radial');
    const { points } = trajectory;

    // Extract data directly from backend (no more finite differences!)
    const r = points.map(p => p.r);
    const phi = points.map(p => p.phi);
    const dr = points.map(p => p.dr);
    const dphi = points.map(p => p.dphi);

    const isRadial = mode === 'radial';

    return (
        <div style={{ width: '100%', height: '100%', display: 'flex', flexDirection: 'column' }}>
            <div className="phase-toggle">
                <button onClick={() => setMode('radial')} className={isRadial ? 'active' : ''}>
                    Radial (r, ṙ)
                </button>
                <button onClick={() => setMode('angular')} className={!isRadial ? 'active' : ''}>
                    Angular (φ, φ̇)
                </button>
            </div>
            <Plot
                data={[{
                    x: isRadial ? r : phi,
                    y: isRadial ? dr : dphi,
                    type: 'scatter',
                    mode: 'lines',
                    line: { color: isRadial ? '#f0f' : '#0ff', width: 1.5 }
                }]}
                layout={{
                    title: {
                        text: isRadial ? 'Radial Phase Space' : 'Angular Phase Space',
                        font: { size: 16, color: '#fff' }
                    },
                    xaxis: {
                        title: { text: isRadial ? 'r (M)' : 'φ (rad)', font: { size: 12 } },
                        gridcolor: '#222',
                        zerolinecolor: '#333',
                        color: '#888'
                    },
                    yaxis: {
                        title: { text: isRadial ? 'dr/dτ' : 'dφ/dτ', font: { size: 12 } },
                        gridcolor: '#222',
                        zerolinecolor: '#333',
                        color: '#888'
                    },
                    paper_bgcolor: '#111',
                    plot_bgcolor: '#111',
                    font: { color: '#888' },
                    autosize: true,
                    margin: { l: 55, r: 20, t: 40, b: 50 }
                }}
                useResizeHandler={true}
                style={{ width: '100%', height: '100%', flex: 1 }}
                config={{ displayModeBar: false }}
            />
        </div>
    );
}

export default PhasePlot;