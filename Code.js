function doGet(e) {
  var sheet = SpreadsheetApp.getActiveSpreadsheet().getActiveSheet();

  var row = [];
  row.push(new Date());
  row.push(e.parameter.d1);
  row.push(e.parameter.d2);
  row.push(e.parameter.d3);
  row.push(e.parameter.d4);
  row.push(e.parameter.d5);
  row.push(e.parameter.d6);
  row.push(e.parameter.d7);

  sheet.appendRow(row);

  var ordersSheet = SpreadsheetApp.getActiveSpreadsheet().getSheetByName("Orders");
  var orders = ordersSheet.getRange("A2:C2").getValues()[0];

  var result = {
    orders: {
      PAIR1: orders[0],
      PAIR2: orders[1],
      PAIR3: orders[2]
    }
  };

  return ContentService.createTextOutput(JSON.stringify(result))
                       .setMimeType(ContentService.MimeType.JSON);
}
