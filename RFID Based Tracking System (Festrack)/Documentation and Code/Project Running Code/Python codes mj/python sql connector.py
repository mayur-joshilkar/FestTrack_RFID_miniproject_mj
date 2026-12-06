import serial
import mysql.connector
from datetime import datetime

# Connect to MySQL Database
db = mysql.connector.connect(
    host="localhost",
    user="root",  # Default user for XAMPP MySQL
    password="",  # Leave blank if no password
    database="rfid_tracking"
)

cursor = db.cursor()

# Open Serial Communication (Check your Arduino COM port in Device Manager)
ser = serial.Serial("COM6", 9600)  # Change 'COM5' based on your system

print("Waiting for RFID scans...")

while True:
    tag_id = ser.readline().decode("utf-8").strip()  # Read RFID ID from serial
    if tag_id:
        print(f"Scanned ID: {tag_id}")
        
        # Sample name & contact (Replace with real input)
        person_name = "-"
        contact_number = "-"
        check_in_time = datetime.now().strftime('%Y-%m-%d %H:%M:%S')
        location = "Entry Gate"

        # Insert data into MySQL
        sql = "INSERT INTO rfid_records (rfid_tag, person_name, contact_number, check_in_time, location) VALUES (%s, %s, %s, %s, %s)"
        values = (tag_id, person_name, contact_number, check_in_time, location)

        cursor.execute(sql, values)
        db.commit()
        print("Data inserted into MySQL!")

db.close()
