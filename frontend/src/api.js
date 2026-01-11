// src/api.js
const API_URL = 'http://localhost:8080';

export async function simulate(params) {
    const response = await fetch(`${API_URL}/api/orbit`, {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify(params)
    });
    return response.json();
}

export async function simulateKerr(params) {
    console.log('simulateKerr called with:', params);
    const response = await fetch(`${API_URL}/api/kerr`, {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify(params)
    });
    const result = await response.json();
    console.log('Kerr result:', result);
    return result;
}

export async function getPotential(params) {
    const response = await fetch(`${API_URL}/api/potential`, {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify(params)
    });
    return response.json();
}

export async function getPhaseData(params) {
    const response = await fetch(`${API_URL}/api/phase`, {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({
            M: params.M,
            L: params.L,
            e_values: [0.94, 0.96, 0.98, 1.0, 1.02, 1.05]
        })
    });
    return response.json();
}

export async function getBifurcation(params) {
    const response = await fetch(`${API_URL}/api/bifurcation`, {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({
            M: params.M,
            L_min: 3.4,
            L_max: 6.0,
            n_points: 200
        })
    });
    return response.json();
}

export async function getBasin3D(params) {
    const response = await fetch(`${API_URL}/api/basin3d`, {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({
            M: params.M || 1.0,
            n_r0: params.n_r0 || 40,
            n_L: params.n_L || 40,
            n_e: params.n_e || 40,
            r0_min: params.r0_min || 6,
            r0_max: params.r0_max || 50,
            L_min: params.L_min || 3.0,
            L_max: params.L_max || 6.0,
            e_min: params.e_min || 0.90,
            e_max: params.e_max || 1.15
        })
    });
    return response.json();
}

export async function getKeplerian(params) {
    const response = await fetch(`${API_URL}/api/keplerian`, {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({
            M: params.M,
            a: params.a || 25.0,
            e: params.ecc || 0.4,
            n_orbits: params.n_orbits || 10,
            points_per_orbit: 200
        })
    });
    return response.json();
}

export async function healthCheck() {
    const response = await fetch(`${API_URL}/health`);
    return response.json();
}