import mysql.connector

db = mysql.connector.connect(
    host="localhost",
    user="root",
    passwd="",
    database="rfid_tracking"
)

cursor = db.cursor()

# Delete the most recent entry
cursor.execute("DELETE FROM rfid_logs ORDER BY id DESC LIMIT 1")
db.commit()

print("Recent entry deleted successfully!")
db.close()
