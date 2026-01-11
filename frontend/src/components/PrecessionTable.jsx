// src/components/PrecessionTable.jsx

function PrecessionTable({ data, params }) {
    if (!data || !params) return null;

    const orbit_type = data.orbit_type || 'unknown';
    const elements = data.elements;
    const precession = data.precession;

    // Kepler precession is always 0
    const keplerPrecession = 0;

    // GR precession from simulation
    const grPrecession = precession?.measured_per_orbit_deg;
    const grTheory = precession?.theoretical_per_orbit_deg;

    let error = null;
    if (grPrecession != null && grTheory != null && grTheory !== 0) {
        error = ((grPrecession - grTheory) / grTheory * 100);
    }

    return (
        <div className="precession-table">
            <table>
                <tbody>
                    <tr className="section-header">
                        <th colSpan={2}>Orbit</th>
                    </tr>
                    <tr>
                        <td>Type</td>
                        <td className={orbit_type}>{orbit_type}</td>
                    </tr>
                    {elements?.a != null && (
                        <tr>
                            <td>a</td>
                            <td>{elements.a.toFixed(2)} M</td>
                        </tr>
                    )}
                    {elements?.e != null && (
                        <tr>
                            <td>ε</td>
                            <td>{elements.e.toFixed(4)}</td>
                        </tr>
                    )}

                    <tr className="section-header">
                        <th colSpan={2}>Precession (°/orbit)</th>
                    </tr>
                    <tr>
                        <td>Kepler</td>
                        <td>0.0000</td>
                    </tr>
                    {grTheory != null && (
                        <tr>
                            <td>GR (theory)</td>
                            <td>{grTheory.toFixed(4)}</td>
                        </tr>
                    )}
                    {grPrecession != null && (
                        <tr>
                            <td>GR (measured)</td>
                            <td>{grPrecession.toFixed(4)}</td>
                        </tr>
                    )}
                    {grPrecession != null && (
                        <tr className="highlight">
                            <td>Δ (GR - Kepler)</td>
                            <td style={{ color: '#0f8' }}>{grPrecession.toFixed(4)}</td>
                        </tr>
                    )}
                    {error != null && (
                        <tr className={Math.abs(error) < 1 ? 'good' : Math.abs(error) < 5 ? 'ok' : 'bad'}>
                            <td>Error</td>
                            <td>{error.toFixed(2)}%</td>
                        </tr>
                    )}
                    {precession?.n_orbits != null && (
                        <tr>
                            <td>Orbits</td>
                            <td>{precession.n_orbits}</td>
                        </tr>
                    )}

                    {!precession && orbit_type === 'bound' && (
                        <tr>
                            <td colSpan={2} style={{ color: '#888', fontStyle: 'italic' }}>
                                Need more orbits for measurement
                            </td>
                        </tr>
                    )}
                    {orbit_type !== 'bound' && (
                        <tr>
                            <td colSpan={2} style={{ color: '#888', fontStyle: 'italic' }}>
                                Precession only for bound orbits
                            </td>
                        </tr>
                    )}
                </tbody>
            </table>
        </div>
    );
}

export default PrecessionTable;