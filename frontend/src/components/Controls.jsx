// src/components/Controls.jsx

function Controls({ params, onChange, onRun, loading }) {
    return (
        <div className="controls">
            <div className="controls-grid">
                <div className="control-group">
                    <label>M <span>{params.M.toFixed(1)}</span></label>
                    <input
                        type="range"
                        min="0.5"
                        max="5"
                        step="0.1"
                        value={params.M}
                        onChange={e => onChange('M', parseFloat(e.target.value))}
                    />
                </div>

                <div className="control-group">
                    <label>L <span>{params.L.toFixed(2)}</span></label>
                    <input
                        type="range"
                        min="3.0"
                        max="6.0"
                        step="0.05"
                        value={params.L}
                        onChange={e => onChange('L', parseFloat(e.target.value))}
                    />
                </div>

                <div className="control-group">
                    <label>e <span>{params.e.toFixed(3)}</span></label>
                    <input
                        type="range"
                        min="0.90"
                        max="1.10"
                        step="0.005"
                        value={params.e}
                        onChange={e => onChange('e', parseFloat(e.target.value))}
                    />
                </div>

                <div className="control-group">
                    <label>r₀ <span>{params.r0.toFixed(1)}</span></label>
                    <input
                        type="range"
                        min="6"
                        max="100"
                        step="1"
                        value={params.r0}
                        onChange={e => onChange('r0', parseFloat(e.target.value))}
                    />
                </div>
            </div>

            <button className="run-button" onClick={onRun} disabled={loading}>
                {loading ? 'Running...' : 'Run'}
            </button>
        </div>
    );
}

export default Controls;