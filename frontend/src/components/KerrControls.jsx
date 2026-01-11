const PRESETS = [
    {
        name: "Eccentric Equatorial",
        desc: "Classic elliptical orbit in the equatorial plane",
        params: { M: 1, a: 0.5, e: 0.97, L: 4.0, Q: 0, r0: 15, theta0: 1.5708 }
    },
    {
        name: "Zoom-Whirl",
        desc: "Plunges close, whirls around, then zooms back out",
        params: { M: 1, a: 0.9, e: 0.98, L: 2.85, Q: 0, r0: 20, theta0: 1.5708 }
    },
    {
        name: "Polar Orbit",
        desc: "High inclination orbit passing over the poles",
        params: { M: 1, a: 0.5, e: 0.96, L: 1.5, Q: 8, r0: 12, theta0: 0.8 }
    },
    {
        name: "Retrograde",
        desc: "Orbiting against the black hole's spin",
        params: { M: 1, a: 0.7, e: 0.97, L: -4.5, Q: 0, r0: 15, theta0: 1.5708 }
    },
    {
        name: "Near-ISCO Plunge",
        desc: "Spiraling in from just inside the ISCO",
        params: { M: 1, a: 0.9, e: 0.95, L: 2.2, Q: 0.5, r0: 4, theta0: 1.4 }
    }
];

export default function KerrControls({ params, onChange, onRun, loading }) {
    const applyPreset = (preset) => {
        Object.entries(preset.params).forEach(([key, value]) => {
            onChange(key, value);
        });
    };

    return (
        <div className="controls">
            <div className="control-group presets">
                <label>Presets</label>
                <select
                    defaultValue=""
                    onChange={e => {
                        const preset = PRESETS.find(p => p.name === e.target.value);
                        if (preset) applyPreset(preset);
                    }}
                >
                    <option value="" disabled>Select an orbit...</option>
                    {PRESETS.map(p => (
                        <option key={p.name} value={p.name}>{p.name}</option>
                    ))}
                </select>
            </div>

            <div className="control-group">
                <label>M (mass)</label>
                <input
                    type="number"
                    step="0.1"
                    value={params.M}
                    onChange={e => onChange('M', parseFloat(e.target.value))}
                />
            </div>
            <div className="control-group">
                <label>a (spin)</label>
                <input
                    type="number"
                    step="0.1"
                    min="0"
                    max="0.99"
                    value={params.a}
                    onChange={e => onChange('a', parseFloat(e.target.value))}
                />
            </div>
            <div className="control-group">
                <label>E (energy)</label>
                <input
                    type="number"
                    step="0.01"
                    value={params.E}
                    onChange={e => onChange('E', parseFloat(e.target.value))}
                />
            </div>
            <div className="control-group">
                <label>L (ang. mom.)</label>
                <input
                    type="number"
                    step="0.1"
                    value={params.L}
                    onChange={e => onChange('L', parseFloat(e.target.value))}
                />
            </div>
            <div className="control-group">
                <label>Q (Carter)</label>
                <input
                    type="number"
                    step="0.5"
                    min="0"
                    value={params.Q}
                    onChange={e => onChange('Q', parseFloat(e.target.value))}
                />
            </div>
            <div className="control-group">
                <label>r₀</label>
                <input
                    type="number"
                    step="1"
                    value={params.r0}
                    onChange={e => onChange('r0', parseFloat(e.target.value))}
                />
            </div>
            <div className="control-group">
                <label>θ₀</label>
                <input
                    type="number"
                    step="0.1"
                    min="0.1"
                    max="3.04"
                    value={params.theta0}
                    onChange={e => onChange('theta0', parseFloat(e.target.value))}
                />
            </div>
            <button onClick={onRun} disabled={loading}>
                {loading ? 'Running...' : 'Simulate'}
            </button>
        </div>
    );
}