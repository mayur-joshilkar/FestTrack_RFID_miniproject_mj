# Fest-Track --- RFID Tracking System for Festivals

**Fest-Track** is an RFID-based attendee identification and tracking
prototype designed to support crowd management and help event staff
locate a person's last recorded checkpoint during large festivals and
public gatherings.

The project was developed as a Community Project for the Department of
Electronics and Telecommunication Engineering, Dr. Babasaheb Ambedkar
Technological University, Lonere.

## Project Overview

At a checkpoint, an attendee presents their RFID card or tag to an
**MFRC522 (RC522) reader**. An **Arduino Uno** reads the tag's unique ID
and provides audible feedback through a buzzer. The scan information is
sent to a computer, stored in a MySQL database, and made available
through a web interface for searching and monitoring.

The report also describes a QR-code concept that can link an attendee to
emergency and medical information. This is part of the proposed system
concept; the core hardware prototype documented in the report is the
Arduino Uno, RC522 reader, RFID tag and buzzer.

## Key Features

-   RFID-based attendee identification using a unique tag UID.
-   Checkpoint scan records with date/time and location fields.
-   Buzzer feedback after a successful scan.
-   MySQL-based storage of attendee and scan information.
-   Web interface concept for viewing and searching records by name or
    RFID tag.
-   Last recorded checkpoint information to assist with lost-person
    enquiries.
-   QR-code concept for accessing emergency contact and medical details.
-   Ngrok is described in the report as an option for remote access to
    the local web application.

## Hardware Requirements

  -----------------------------------------------------------------------
  Component                           Purpose
  ----------------------------------- -----------------------------------
  Arduino Uno (ATmega328P)            Reads RFID data and controls the
                                      buzzer

  MFRC522 / RC522 RFID reader         Reads the UID from an RFID card or
                                      tag

  RFID card / passive tag             Provides a unique identifier for an
                                      attendee

  Buzzer                              Gives audible scan confirmation

  Jumper wires                        Connect the components
  -----------------------------------------------------------------------

## Software and Technologies

-   **Arduino IDE** --- writing and uploading the Arduino sketch.
-   **C/C++ (Arduino)** --- microcontroller programming.
-   **Python** --- serial communication with the Arduino and database
    insertion in the report's code example.
-   **MySQL** --- storing RFID records.
-   **XAMPP** --- local server/database environment described in the
    report.
-   **PHP, HTML, CSS and JavaScript** --- web data endpoint and
    dashboard code shown in the report.
-   **Visual Studio Code** --- code editing.
-   **Ngrok** --- optional remote access to a locally hosted web
    application.

> **Implementation note:** The report mentions Flask in its overview and
> working description, while its software/code chapter shows a Python
> serial-to-MySQL script and a PHP/HTML/JavaScript dashboard. Confirm
> which backend is present in the actual project files before following
> setup instructions. This README does not assume that all of these
> backend approaches are used simultaneously.

## System Workflow

1.  Register an attendee and associate their details with an RFID UID.
2.  The attendee presents the RFID card/tag at a checkpoint.
3.  The RC522 reader detects the tag and sends its UID to the Arduino
    Uno over SPI.
4.  The Arduino processes the UID and activates the buzzer as scan
    feedback.
5.  The UID is transmitted to the computer over USB serial
    communication.
6.  The computer-side program records the scan, timestamp and
    checkpoint/location in MySQL.
7.  Event staff can view or search the stored records through the web
    interface.
8.  If a person is reported missing, staff can search their details and
    check the last recorded scan location.

## RC522 to Arduino Uno Connections

The report documents the following SPI wiring:

  RC522 pin   Arduino Uno pin
  ----------- -----------------
  SDA / SS    Digital 10
  SCK         Digital 13
  MOSI        Digital 11
  MISO        Digital 12
  RST         Digital 9
  VCC         3.3V
  GND         GND

The buzzer's positive terminal is connected to a digital output pin. The
report's Arduino code defines the buzzer pin as **D3**. The
circuit-description section gives D7 as an example, so use the pin
configured in the actual sketch and wire accordingly.

**Important:** The RC522 is a 3.3V module. Connect its VCC to the
Arduino's 3.3V supply, not 5V.

## Database Information

The code examples in the report use the database name `rfid_tracking`
and a table named `rfid_records`.

The record fields shown include:

-   `rfid_tag`
-   `person_name`
-   `contact_number`
-   `check_in_time`
-   `location`

The PHP example also queries the records by attendee name or RFID tag
and sorts them by check-in time.

## Getting Started

The report describes the following development environment. Exact
commands and configuration depend on the backend version included in
your source code.

1.  Install the Arduino IDE and the MFRC522 library.
2.  Connect the RC522 reader and buzzer to the Arduino Uno using the
    wiring table above.
3.  Open the Arduino sketch, confirm the SS, reset and buzzer pin
    definitions, select the correct Arduino Uno board and serial port,
    then upload the sketch.
4.  Start the MySQL service through XAMPP and create the database/table
    expected by your computer-side program.
5.  Install the Python packages required by the serial/database script,
    if that is the backend being used.
6.  Configure the correct serial port and baud rate. The report's
    example uses **9600 baud**; the Python script must match the Arduino
    sketch.
7.  Configure and run the web application/API that reads the database.
8.  Scan a test RFID card and verify that its UID appears in the serial
    output and that a corresponding record is stored in MySQL.
9.  Open the dashboard and confirm that the record can be viewed and
    searched.

Do not expose a development database or dashboard publicly without
adding appropriate authentication, access controls and secure
configuration.

## Applications

-   Large festivals and public gatherings.
-   Entry and exit checkpoint monitoring.
-   Lost-person assistance using the last recorded checkpoint.
-   Restricted-area access monitoring (with authorization logic added).
-   Potential adaptation for schools, colleges, hospitals and
    disaster-response settings.

## Limitations and Considerations

-   The RC522 is a short-range reader; the report gives a typical range
    of approximately 3--5 cm. Attendees need to present their tags close
    to the reader.
-   A checkpoint scan records a person's presence at that checkpoint; it
    does **not** provide continuous GPS-style tracking between
    checkpoints.
-   The prototype depends on the reader locations and the availability
    of the computer, database and network connection.
-   The report's QR medical-information feature and remote access are
    described as system concepts; verify their implementation in the
    source code before presenting them as completed features.
-   Personal and medical information is sensitive. A real deployment
    needs informed consent, minimal data collection, role-based access,
    secure transmission, retention rules and protection against
    unauthorized access.

## Future Scope

The report identifies these possible extensions:

-   Cloud-based database storage and remote real-time monitoring.
-   Mobile applications for event organizers and attendees.
-   AI/ML-based crowd-density and movement analysis using checkpoint
    scan data.
-   RFID-based cashless payments.
-   Additional identity verification, including biometric methods.
-   Adaptation for disaster management, hospitals, schools/colleges and
    public transport.

## Project Team

-   Mayur Prabhakar Joshilkar
-   Aditya Makarand Pawar
-   Disha Basveshvar Motipawle
-   Yukta Subhash Tembe
-   Noopur Sanjay Watere

**Project Guide:** Prof. T. U. Mahagaonkar\
**Department:** Electronics and Telecommunication Engineering\
**Institute:** Dr. Babasaheb Ambedkar Technological University, Lonere\
**Academic Year:** 2024--2025

## Acknowledgement

This README is based on the project report titled *"RFID Tracking System
for Festivals (Fest-Track)"*. It summarizes the documented prototype,
architecture, components and proposed extensions. Refer to the project
source code for the exact implementation and configuration.
