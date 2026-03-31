let debounceTimer;

const compileMarkdown = async () => {
    const markdownInput = document.getElementById('markdown-input').value;
    const errorBox = document.getElementById('error-box');
    const htmlOutput = document.getElementById('html-output');
    const renderedOutput = document.getElementById('rendered-output');
    const astOutput = document.getElementById('ast-output');
    const warningBox = document.getElementById('warning-box');

    // Reset UI
    errorBox.classList.add('hidden');
    errorBox.innerText = '';
    warningBox.classList.add('hidden');
    warningBox.innerText = '';
    htmlOutput.innerText = 'Compiling...';
    renderedOutput.innerHTML = '';
    astOutput.innerText = '';

    if (!markdownInput.trim()) {
        htmlOutput.innerText = '';
        return;
    }

    try {
        // Send request to the Node.js API
        const response = await fetch('http://localhost:3000/compile', {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json'
            },
            body: JSON.stringify({ markdown: markdownInput })
        });

        const data = await response.json();

        // Handle Compiler Syntax Errors
        if (data.error) {
            errorBox.innerText = `Compiler Error: ${data.error}`;
            errorBox.classList.remove('hidden');
            htmlOutput.innerText = 'Compilation failed.';
            return;
        }
        // Handle Compiler Warnings
        if (data.warnings && data.warnings.length > 0) {
            warningBox.innerHTML = '⚠️ <strong>Compiler Warnings:</strong><br>' + data.warnings.join('<br>');
            warningBox.classList.remove('hidden');
        }
        // Display Generated HTML
        htmlOutput.innerText = data.html;

        // Display Rendered Preview
        renderedOutput.innerHTML = data.html;

        // Display AST JSON
        astOutput.innerText = JSON.stringify(data.ast, null, 2);

    } catch (err) {
        errorBox.innerText = `Network Error: Could not connect to compiler API. Is your Node server running?`;
        errorBox.classList.remove('hidden');
        htmlOutput.innerText = '';
    }
};

document.getElementById('compile-btn').addEventListener('click', async (event) => {
    event.preventDefault();
    await compileMarkdown();
});

document.getElementById('markdown-input').addEventListener('input', () => {
    clearTimeout(debounceTimer);
    debounceTimer = setTimeout(compileMarkdown, 300); // 300ms debounce
});

document.getElementById('clear-btn').addEventListener('click', (event) => {
    event.preventDefault(); // Prevent page reload

    // 1. Clear the input box
    document.getElementById('markdown-input').value = '';

    // 2. Hide and clear the error box
    const errorBox = document.getElementById('error-box');
    errorBox.classList.add('hidden');
    errorBox.innerText = '';

    // 3. Clear all three output panels
    document.getElementById('html-output').innerText = '';
    document.getElementById('rendered-output').innerHTML = '';
    document.getElementById('ast-output').innerText = '';
});

// Copy HTML to Clipboard logic
document.getElementById('copy-html-btn').addEventListener('click', async (event) => {
    event.preventDefault();
    
    const htmlOutput = document.getElementById('html-output').innerText;
    const copyBtn = document.getElementById('copy-html-btn');

    // Don't try to copy if it's empty or showing an error state
    if (!htmlOutput || htmlOutput === 'Compiling...' || htmlOutput === 'Compilation failed.') {
        return;
    }

    try {
        // Write the text to the system clipboard
        await navigator.clipboard.writeText(htmlOutput);
        
        // Visual feedback
        copyBtn.innerText = '👻 Copied!';
        copyBtn.style.backgroundColor = '#d4edda';
        copyBtn.style.borderColor = '#c3e6cb';
        
        // Reset the button after 2 seconds
        setTimeout(() => {
            copyBtn.innerText = '©️ Copy';
            copyBtn.style.backgroundColor = 'transparent';
            copyBtn.style.borderColor = '#bdc3c7';
        }, 2000);
        
    } catch (err) {
        console.error('Failed to copy text: ', err);
        copyBtn.innerText = ' Error';
    }
});