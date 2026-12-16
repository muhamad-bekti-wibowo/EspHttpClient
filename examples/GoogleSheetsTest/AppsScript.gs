// Tempel di Apps Script yang terhubung ke Spreadsheet, lalu Deploy sebagai Web app.
// Setiap kali kode diubah, buat "New deployment" lagi (atau Manage deployments > Edit > New version).
function doPost(e) {
  var sheet = SpreadsheetApp.getActiveSpreadsheet().getActiveSheet();
  if (sheet.getLastRow() === 0) {
    sheet.appendRow(["Waktu", "ID", "Angka", "Teks"]);
  }
  try {
    var d = JSON.parse(e.postData.contents);
    sheet.appendRow([new Date(), d.id, d.angka, d.teks]);
    return ContentService.createTextOutput("OK");
  } catch (err) {
    return ContentService.createTextOutput("ERROR: " + err);
  }
}

// Buka URL /exec di browser untuk memeriksa bahwa deploy-nya hidup.
function doGet() {
  return ContentService.createTextOutput("Script hidup");
}
