// src/App.jsx
import { useState } from 'react';
import { simulate, getPotential, getPhaseData, getBifurcation, getBasin3D, simulateKerr } from './api';
import Controls from './components/Controls';
import KerrControls from './components/KerrControls';
import OrbitPlot from './components/OrbitPlot';
import PhasePlot from './components/PhasePlot';
import PotentialPlot from './components/PotentialPlot';
import PhasePortraitPlot from './components/PhasePortraitPlot';
import BifurcationPlot from './components/BifurcationPlot';
import Basin3DPlot from './components/Basin3DPlot';
import ComparisonPlot from './components/ComparisonPlot';
import PrecessionTable from './components/PrecessionTable';
import Kerr3DPlot from './components/Kerr3DPlot';
import KerrInfoPanel from './components/KerrInfoPanel';
import './App.css';

function App() {
    const [tab, setTab] = useState(0);

    // Schwarzschild params
    const [params, setParams] = useState({
        M: 1.0,
        L: 4.6,
        e: 0.97,
        r0: 30.0
    });

    // Kerr params
    const [kerrParams, setKerrParams] = useState({
        M: 1.0,
        a: 0.9,
        e: 0.95,
        L: 2.5,
        Q: 2.0,
        r0: 8.0,
        theta0: 1.2
    });

    const [trajectory, setTrajectory] = useState(null);
    const [potential, setPotential] = useState(null);
    const [phaseData, setPhaseData] = useState(null);
    const [bifurcationData, setBifurcationData] = useState(null);
    const [basin3D, setBasin3D] = useState(null);
    const [kerrData, setKerrData] = useState(null);
    const [loading, setLoading] = useState(false);
    const [error, setError] = useState(null);

    const handleParamChange = (key, value) => {
        setParams(prev => ({ ...prev, [key]: value }));
    };

    const handleKerrParamChange = (key, value) => {
        setKerrParams(prev => ({ ...prev, [key]: value }));
    };

    const runOrbit = async () => {
        setLoading(true);
        setError(null);
        try {
            const [trajResult, potResult] = await Promise.all([
                simulate(params),
                getPotential(params)
            ]);
            if (trajResult.error) setError(trajResult.error);
            else setTrajectory(trajResult);
            if (!potResult.error) setPotential(potResult);
        } catch (err) {
            setError(err.message);
        }
        setLoading(false);
    };

    const runNonlinear = async () => {
        setLoading(true);
        setError(null);
        try {
            const [phaseResult, bifResult] = await Promise.all([
                getPhaseData(params),
                getBifurcation(params)
            ]);
            if (!phaseResult.error) setPhaseData(phaseResult);
            if (!bifResult.error) setBifurcationData(bifResult);
        } catch (err) {
            setError(err.message);
        }
        setLoading(false);
    };

    const run3DAnalysis = async () => {
        setLoading(true);
        setError(null);
        try {
            const [basinResult, bifResult] = await Promise.all([
                getBasin3D({ M: params.M, n_r0: 40, n_L: 40, n_e: 40 }),
                getBifurcation(params)
            ]);
            if (!basinResult.error) setBasin3D(basinResult);
            else setError(basinResult.error);
            if (!bifResult.error) setBifurcationData(bifResult);
        } catch (err) {
            setError(err.message);
        }
        setLoading(false);
    };

    const runKerr = async () => {
        setLoading(true);
        setError(null);
        try {
            const result = await simulateKerr(kerrParams);
            if (result.error) setError(result.error);
            else setKerrData(result);
        } catch (err) {
            setError(err.message);
        }
        setLoading(false);
    };

    const getRunFunction = () => {
        switch (tab) {
            case 0: return runOrbit;
            case 1: return runNonlinear;
            case 2: return runOrbit;
            case 3: return run3DAnalysis;
            case 4: return runKerr;
            default: return runOrbit;
        }
    };

    return (
        <div className="app">
            <header>
                <h1>Black Hole Orbit Simulator</h1>
            </header>

            <div className="tabs">
                <button className={tab === 0 ? 'active' : ''} onClick={() => setTab(0)}>Orbit</button>
                <button className={tab === 1 ? 'active' : ''} onClick={() => setTab(1)}>Phase Space</button>
                <button className={tab === 2 ? 'active' : ''} onClick={() => setTab(2)}>GR vs Kepler</button>
                <button className={tab === 3 ? 'active' : ''} onClick={() => setTab(3)}>Parameter Space</button>
                <button className={tab === 4 ? 'active kerr' : 'kerr'} onClick={() => setTab(4)}>Kerr 3D</button>
            </div>

            {tab !== 4 ? (
                <Controls
                    params={params}
                    onChange={handleParamChange}
                    onRun={getRunFunction()}
                    loading={loading}
                />
            ) : (
                <KerrControls
                    params={kerrParams}
                    onChange={handleKerrParamChange}
                    onRun={runKerr}
                    loading={loading}
                />
            )}

            {error && <div className="error">{error}</div>}

            {tab === 0 && (
                <div className="tab-content">
                    <div className="plots grid-2">
                        <div className="plot-container">
                            {trajectory && <OrbitPlot trajectory={trajectory} params={params} />}
                        </div>
                        <div className="plot-container">
                            {potential && <PotentialPlot potential={potential} params={params} />}
                        </div>
                    </div>
                    <div className="plots grid-1">
                        <div className="plot-container">
                            {trajectory && <PhasePlot trajectory={trajectory} />}
                        </div>
                    </div>
                </div>
            )}

            {tab === 1 && (
                <div className="tab-content">
                    <div className="plots grid-2">
                        <div className="plot-container">
                            {phaseData && <PhasePortraitPlot data={phaseData} params={params} trajectory={trajectory} />}
                        </div>
                        <div className="plot-container">
                            {bifurcationData && <BifurcationPlot data={bifurcationData} />}
                        </div>
                    </div>
                </div>
            )}

            {tab === 2 && (
                <div className="tab-content">
                    <div className="plots grid-2">
                        <div className="plot-container large">
                            {trajectory?.keplerian && <ComparisonPlot trajectory={trajectory} params={params} />}
                        </div>
                        <div className="plot-container">
                            {trajectory && <PrecessionTable data={trajectory} params={params} />}
                        </div>
                    </div>
                </div>
            )}

            {tab === 3 && (
                <div className="tab-content">
                    <div className="plots grid-1">
                        <div className="plot-container extra-large">
                            {basin3D && <Basin3DPlot data={basin3D} bifurcation={bifurcationData} />}
                        </div>
                    </div>
                </div>
            )}

            {tab === 4 && (
                <div className="tab-content">
                    <div className="plots grid-kerr">
                        <div className="plot-container kerr-plot">
                            <Kerr3DPlot trajectory={kerrData} params={kerrParams} />
                        </div>
                        <div className="plot-container kerr-info">
                            <KerrInfoPanel data={kerrData} />
                        </div>
                    </div>
                </div>
            )}
        </div>
    );
}

export default App;