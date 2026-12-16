// Tempel di Google Apps Script yang terhubung ke spreadsheet, lalu Deploy sebagai Web app.
function doPost(e) {
  var data = JSON.parse(e.postData.contents);
  var sheet = SpreadsheetApp.getActiveSpreadsheet().getActiveSheet();
  sheet.appendRow([new Date(), data.suhu]);
  return ContentService.createTextOutput("OK");
}
