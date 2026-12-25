// Dijalankan Google setiap kali ESP32 mengirim data (HTTP POST).
function doPost(e) {
  try {
    var sheet = SpreadsheetApp.getActiveSpreadsheet().getSheets()[0]; // tab pertama
    if (sheet.getLastRow() === 0) {
      sheet.appendRow(["Waktu", "Suhu", "Kelembapan"]);
    }
    var data = JSON.parse(e.postData.contents);
    sheet.appendRow([new Date(), data.suhu, data.kelembapan]);
    return ContentService.createTextOutput("OK");
  } catch (err) {
    return ContentService.createTextOutput("ERROR: " + err);
  }
}

// Untuk tes: buka URL /exec di browser, harus muncul "Script hidup".
function doGet() {
  return ContentService.createTextOutput("Script hidup");
}
