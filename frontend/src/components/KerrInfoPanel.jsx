export default function KerrInfoPanel({ data }) {
    if (!data) {
        return <div className="info-panel empty">No data</div>;
    }

    return (
        <div className="info-panel">
            <h3>Kerr Orbit Info</h3>
            <table>
                <tbody>
                    <tr>
                        <td>Orbit Type</td>
                        <td className={`orbit-type ${data.orbit_type}`}>{data.orbit_type}</td>
                    </tr>
                    <tr>
                        <td>r range</td>
                        <td>{data.r_min?.toFixed(2)} — {data.r_max?.toFixed(2)} M</td>
                    </tr>
                    <tr>
                        <td>θ range</td>
                        <td>{(data.theta_min * 180 / Math.PI)?.toFixed(1)}° — {(data.theta_max * 180 / Math.PI)?.toFixed(1)}°</td>
                    </tr>
                    <tr className="separator"><td colSpan="2">Horizons</td></tr>
                    <tr>
                        <td>Outer horizon</td>
                        <td>{data.horizon?.toFixed(3)} M</td>
                    </tr>
                    <tr>
                        <td>Ergosphere (eq)</td>
                        <td>{data.ergosphere_equator?.toFixed(3)} M</td>
                    </tr>
                    <tr>
                        <td>Ergosphere (pole)</td>
                        <td>{data.ergosphere_pole?.toFixed(3)} M</td>
                    </tr>
                    <tr className="separator"><td colSpan="2">ISCO</td></tr>
                    <tr>
                        <td>Prograde</td>
                        <td>{data.isco_prograde?.toFixed(3)} M</td>
                    </tr>
                    <tr>
                        <td>Retrograde</td>
                        <td>{data.isco_retrograde?.toFixed(3)} M</td>
                    </tr>
                    <tr className="separator"><td colSpan="2">Integration</td></tr>
                    <tr>
                        <td>Points</td>
                        <td>{data.points?.length || 0}</td>
                    </tr>
                </tbody>
            </table>
        </div>
    );
}