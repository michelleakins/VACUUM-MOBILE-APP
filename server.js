const { SerialPort } = require('serialport');
const { ReadlineParser } = require('@serialport/parser-readline');
const express = require('express');
const app = express();
const fs = require('fs');
const http = require('http').createServer(app);
const io = require('socket.io')(http);

// -------------------- COUNTERS --------------------
let loads = 0;
let trash = 0;

// Load saved values if files exist
if (fs.existsSync('loads.txt')) {
  loads = parseInt(fs.readFileSync('loads.txt', 'utf8')) || 0;
}

if (fs.existsSync('trash.txt')) {
  trash = parseInt(fs.readFileSync('trash.txt', 'utf8')) || 0;
}


// Serve your HTML/CSS/JS files
app.use(express.static(__dirname));

// Open Arduino serial port
const port = new SerialPort({ path: 'COM3', baudRate: 9600 });
const parser = port.pipe(new ReadlineParser({ delimiter: '\n' }));

// Websocket connection
io.on('connection', (socket) => {
  console.log("Client joined");
  socket.emit("loadUpdate", loads);
  socket.emit("trashUpdate", trash);
});


// When Arduino sends data
parser.on('data', data => {
  data = data.trim();
  console.log("Arduino:", data);

  // LOAD
  if (data === "LOAD") {
    loads++;
    fs.writeFileSync("loads.txt", String(loads));
    io.emit("loadUpdate", loads);
    console.log("Loads updated:", loads);
  }

  // TRASH
  if (data === "TRASH") {
    trash++;
    fs.writeFileSync("trash.txt", String(trash));
    io.emit("trashUpdate", trash);
    console.log("Trash updated:", trash);
  }
});





// Start server
http.listen(3000, () => {
  console.log("Server running at http://localhost:3000");
});
