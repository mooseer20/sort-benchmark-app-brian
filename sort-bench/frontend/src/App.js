import { useState } from "react";
import { 
    BarChart,
    Bar,
    XAxis,
    YAxis,
    Tooltip,
    CartesianGrid,
    ResponsiveContainer
} from "recharts";
import "./App.css";

function App() {
    const [data, setData] = useState([]);
    const [size , setSize] = useState(2000);

    const runBenchmark = async () => {
        const res = await fetch(`http://localhost:5001/benchmark?size=${size}`);
        const result = await res.json();
        setData(result);
    };

    return (
        <div className="app-container">
            <nav className="navbar">
                <div className="logo-section">
                    <div className="logo-icon">S</div> 
                    <span className="logo-text">SortBench</span>
                </div>
                <div className="nav-links">
                    <a href="#how-it-works">How it works</a>
                </div>
            </nav>

            <main className="content">
                <header className="page-header">
                    <h1>Sorting Algorithms Efficiency with Brian</h1>
                    <p>Compare the speed of different sorting algorithms in real-time.</p>
                </header>

                <section className="controls-card" style={{ display: "flex", flexDirection: "column", gap: "12px", alignItems: "flex-start" }}>
                    <input type = "number"
                        value ={size}
                        onChange={(e)=> setSize(e.target.value)}
                        placeholder="Array chaps"
                        min = "100"
                        max="100000"
                        />
                        <button   className="run-btn" onClick={runBenchmark}>
                        RUN BENCHMARK </button>
                        </section>
                

                <section className="chart-card">
                    <h3>Sorting Time Results (ms)</h3>
                    <div className="chart-container">
                        <ResponsiveContainer width="100%" height={350}>
                            <BarChart data={data}>
                                <CartesianGrid strokeDasharray="3 3" />
                                <XAxis dataKey="name" />
                                <YAxis />
                                <Tooltip cursor={{ fill: '#f0f4f8' }} />
                                <Bar dataKey="time" fill="#4A90E2" radius={[4, 4, 0, 0]} />
                            </BarChart>
                        </ResponsiveContainer>
                    </div>
                </section>
            </main>
        </div>
    );
}

export default App;
