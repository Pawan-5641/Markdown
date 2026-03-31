const express = require('express');
const cors = require('cors');
const { exec } = require('child_process');
const fs = require('fs');
const path = require('path');
const os = require('os');

const app = express();
app.use(cors());
app.use(express.json());

// This endpoint receives the Markdown text from the frontend
app.post('/compile', (req, res) => {
    const markdown = req.body.markdown;
    
    if (!markdown) {
        return res.status(400).json({ error: "No markdown provided." });
    }

    // 1. Create a temporary markdown file in the OS temp folder with a unique name
    const tempFilePath = path.join(os.tmpdir(), `temp-${Date.now()}-${Math.random().toString(36).substring(7)}.md`);
    fs.writeFileSync(tempFilePath, markdown);

    // 2. Point to your compiled C++ executable in the backend folder
    const compilerPath = path.join(__dirname, '../backend/mdcompiler.exe');

    // 3. Execute the C++ compiler
    exec(`"${compilerPath}" "${tempFilePath}"`, (error, stdout, stderr) => {
        // Clean up the temp file so they don't pile up
        if (fs.existsSync(tempFilePath)) {
            fs.unlinkSync(tempFilePath);
        }

        if (error) {
            console.error(`Execution error: ${error}`);
            return res.status(500).json({ error: "Failed to execute compiler." });
        }
        
        // 4. Send the C++ JSON output directly to the frontend
        try {
            const result = JSON.parse(stdout);
            res.json(result);
        } catch (e) {
            console.error("Parse error:", stdout);
            res.status(500).json({ error: "Failed to parse compiler output." });
        }
    });
});

const PORT = 3000;
app.listen(PORT, () => {
    console.log(`Compiler API running successfully on http://localhost:${PORT}`);
});