const express = require('express');
const cors = require('cors');
const path = require('path');
const { spawn } = require('child_process');
const fs = require('fs');

const app = express();
const PORT = 3000;

app.use(cors());
app.use(express.json());
app.use(express.static(path.join(__dirname, 'frontend')));

app.get('/', (req, res) => {
    res.sendFile(path.join(__dirname, 'frontend', 'dashboard.html'));
});

function callCppBackend(action, data, res) {
    const cppPath = path.join(__dirname, 'backend', 'library_system.exe');
    const backendPath = path.join(__dirname, 'backend');
    
    if (!fs.existsSync(cppPath)) {
        return res.status(500).json({ error: 'C++ executable not found' });
    }
    
    const inputData = JSON.stringify({
        action: action,
        ...data
    });
    
    console.log('Sending to C++:', inputData);
    
    const cppProcess = spawn(cppPath, [], {
        cwd: backendPath,
        stdio: ['pipe', 'pipe', 'pipe']
    });
    
    let outputData = '';
    let errorData = '';
    
    cppProcess.stdout.on('data', (data) => {
        outputData += data.toString();
    });
    
    cppProcess.stderr.on('data', (data) => {
        errorData += data.toString();
    });
    
    cppProcess.on('close', (code) => {
        if (errorData) {
            console.error('C++ stderr:', errorData);
        }
        
        try {
            // Try to find JSON in the output
            const jsonMatch = outputData.match(/\{.*\}/s);
            if (jsonMatch) {
                const result = JSON.parse(jsonMatch[0]);
                res.json(result);
            } else {
                const result = JSON.parse(outputData);
                res.json(result);
            }
        } catch (e) {
            console.error('Failed to parse C++ output:', outputData);
            res.status(500).json({ 
                success: false,
                error: 'Invalid JSON from C++', 
                raw: outputData 
            });
        }
    });
    
    cppProcess.stdin.write(inputData);
    cppProcess.stdin.end();
}

// API Routes
app.get('/api/books', (req, res) => callCppBackend('getAllBooks', {}, res));
app.get('/api/members', (req, res) => callCppBackend('getAllMembers', {}, res));
app.get('/api/issues', (req, res) => callCppBackend('getAllIssues', {}, res));

app.post('/api/books', (req, res) => callCppBackend('addBook', req.body, res));
app.post('/api/members', (req, res) => callCppBackend('addMember', req.body, res));
app.post('/api/issue', (req, res) => callCppBackend('issueBook', req.body, res));
app.post('/api/return', (req, res) => callCppBackend('returnBook', req.body, res));

app.listen(PORT, () => {
    console.log(`Server running at http://localhost:${PORT}`);
});