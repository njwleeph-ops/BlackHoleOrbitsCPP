// src/components/Basin3DPlot.jsx
import Plot from 'react-plotly.js';
import { useState } from 'react';

function Basin3DPlot({ data, bifurcation }) {
    const [showBound, setShowBound] = useState(true);
    const [showUnbound, setShowUnbound] = useState(true);
    const [showPlunge, setShowPlunge] = useState(true);
    const [showForbidden, setShowForbidden] = useState(false);
    const [showBifurcation, setShowBifurcation] = useState(true);

    if (!data) return null;

    const { bound, unbound, plunge, forbidden, stats } = data;

    const traces = [];

    if (showBound && bound.length > 0) {
        traces.push({
            x: bound.map(p => p.r0),
            y: bound.map(p => p.L),
            z: bound.map(p => p.e),
            type: 'scatter3d',
            mode: 'markers',
            marker: { color: '#0af', size: 2, opacity: 0.6 },
            name: `Bound ${(stats.bound_fraction * 100).toFixed(1)}%`
        });
    }

    if (showUnbound && unbound.length > 0) {
        traces.push({
            x: unbound.map(p => p.r0),
            y: unbound.map(p => p.L),
            z: unbound.map(p => p.e),
            type: 'scatter3d',
            mode: 'markers',
            marker: { color: '#f80', size: 2, opacity: 0.6 },
            name: `Unbound ${(stats.unbound_fraction * 100).toFixed(1)}%`
        });
    }

    if (showPlunge && plunge.length > 0) {
        traces.push({
            x: plunge.map(p => p.r0),
            y: plunge.map(p => p.L),
            z: plunge.map(p => p.e),
            type: 'scatter3d',
            mode: 'markers',
            marker: { color: '#f44', size: 2, opacity: 0.6 },
            name: `Plunge ${(stats.plunge_fraction * 100).toFixed(1)}%`
        });
    }

    if (showForbidden && forbidden.length > 0) {
        traces.push({
            x: forbidden.map(p => p.r0),
            y: forbidden.map(p => p.L),
            z: forbidden.map(p => p.e),
            type: 'scatter3d',
            mode: 'markers',
            marker: { color: '#666', size: 2, opacity: 0.3 },
            name: `Forbidden ${(stats.forbidden_fraction * 100).toFixed(1)}%`
        });
    }

    // Add bifurcation curves
    if (bifurcation && showBifurcation) {
        const { stable, unstable, L_isco, r_isco } = bifurcation;

        if (stable?.length > 0) {
            traces.push({
                x: stable.map(pt => pt.r),
                y: stable.map(pt => pt.L),
                z: stable.map(pt => Math.sqrt(2 * pt.E + 1)),
                type: 'scatter3d',
                mode: 'lines',
                line: { color: '#0f8', width: 6 },
                name: 'Stable'
            });
        }

        if (unstable?.length > 0) {
            traces.push({
                x: unstable.map(pt => pt.r),
                y: unstable.map(pt => pt.L),
                z: unstable.map(pt => Math.sqrt(2 * pt.E + 1)),
                type: 'scatter3d',
                mode: 'lines',
                line: { color: '#f44', width: 6 },
                name: 'Unstable'
            });
        }

        if (L_isco && r_isco && stable?.length > 0) {
            const iscoE = stable[0].E;
            traces.push({
                x: [r_isco],
                y: [L_isco],
                z: [Math.sqrt(2 * iscoE + 1)],
                type: 'scatter3d',
                mode: 'markers',
                marker: { color: '#fff', size: 6, symbol: 'diamond' },
                name: 'ISCO'
            });
        }
    }

    return (
        <div className="basin-3d-container">
            <div className="view-toggle">
                <button
                    className={showBound ? 'active bound' : 'bound'}
                    onClick={() => setShowBound(!showBound)}
                >
                    Bound
                </button>
                <button
                    className={showUnbound ? 'active unbound' : 'unbound'}
                    onClick={() => setShowUnbound(!showUnbound)}
                >
                    Unbound
                </button>
                <button
                    className={showPlunge ? 'active plunge' : 'plunge'}
                    onClick={() => setShowPlunge(!showPlunge)}
                >
                    Plunge
                </button>
                <button
                    className={showForbidden ? 'active forbidden' : 'forbidden'}
                    onClick={() => setShowForbidden(!showForbidden)}
                >
                    Forbidden
                </button>
                <span className="separator">|</span>
                <button
                    className={showBifurcation ? 'active' : ''}
                    onClick={() => setShowBifurcation(!showBifurcation)}
                >
                    Bifurcation
                </button>
            </div>

            <Plot
                data={traces}
                layout={{
                    scene: {
                        xaxis: {
                            title: 'r₀',
                            gridcolor: '#333',
                            backgroundcolor: '#111'
                        },
                        yaxis: {
                            title: 'L',
                            gridcolor: '#333',
                            backgroundcolor: '#111'
                        },
                        zaxis: {
                            title: 'e',
                            gridcolor: '#333',
                            backgroundcolor: '#111'
                        },
                        bgcolor: '#111',
                        camera: { eye: { x: 1.5, y: 1.5, z: 1.2 } }
                    },
                    paper_bgcolor: '#111',
                    font: { color: '#888' },
                    showlegend: true,
                    legend: { x: 0.02, y: 0.98, bgcolor: 'rgba(0,0,0,0.7)', font: { size: 9 } },
                    autosize: true,
                    margin: { l: 0, r: 0, t: 10, b: 0 }
                }}
                useResizeHandler={true}
                style={{ width: '100%', height: '100%' }}
                config={{ displayModeBar: true, displaylogo: false }}
            />
        </div>
    );
}

export default Basin3DPlot;