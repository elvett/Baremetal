import serial
import csv
import os
import time
from datetime import datetime

# === SETTINGS ===
SERIAL_PORT = '/dev/ttyACM0'  # Change to /dev/ttyUSB0 or your COM port if needed
BAUD_RATE = 115200
CSV_FILE = 'meteo_telemetry.csv'
# =================

def init_csv():
    file_exists = os.path.isfile(CSV_FILE)
    with open(CSV_FILE, mode='a', newline='', encoding='utf-8') as f:
        writer = csv.writer(f)
        if not file_exists:
            # Column headers for the Excel/CSV table
            writer.writerow(['PC Date', 'MCU Time', 'Temperature', 'Pressure (hPa)', 'Humidity (%)'])

def main():
    init_csv()
    print(f"[*] Starting weather station logger...")
    print(f"[*] Listening on port: {SERIAL_PORT} at {BAUD_RATE} baud")
    print(f"[*] Data will be saved to: {os.path.abspath(CSV_FILE)}")
    print("[*] Press Ctrl+C to stop\n" + "-"*50)

        try:
            # Open serial port
            with serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1) as ser:
                # Clear input buffers before starting
                ser.reset_input_buffer()
                
                # IMPORTANT: Pause to stabilize connection and let MCU finish rebooting
                print("[*] Connection established. Waiting for board stabilization (2 sec)...")
                time.sleep(2)
                
                # Get current time from PC and format it as "HH:MM:SS"
                current_pc_time = datetime.now().strftime('%H:%M:%S')
                # Format the command expected by Parse_And_Set_Time in STM32
                sync_command = f"TIME:{current_pc_time}\n"
                
                print(f"[>] Sending synchronization command: {sync_command.strip()}")
                # Send bytes to UART. The '\n' character will terminate UART_ReadString on MCU
                ser.write(sync_command.encode('utf-8'))
                
                print("[*] Synchronization complete. Switching to log collection mode...\n" + "="*50)
                
                # Main loop to read data from STM32
                while True:
                    if ser.in_waiting > 0:
                        raw_line = ser.readline()
                        
                        try:
                            # Decode bytes to text
                            line = raw_line.decode('utf-8', errors='ignore').strip()
                        except Exception:
                            continue

                        # Look for our data marker from STM32
                        if line.startswith('[DATA]'):
                            print(f"[RECEIVED]: {line}")
                            
                            # Remove [DATA] marker and split the string by " | "
                            payload = line.replace('[DATA]', '').strip()
                            parts = [part.strip() for part in payload.split('|')]
                            
                            # Verify all 4 parameters are present (Time, T, P, H)
                            if len(parts) == 4:
                                mcu_time, temp, press, hum = parts
                                current_date = datetime.now().strftime('%Y-%m-%d')
                                
                                # Append data row to the CSV table
                                with open(CSV_FILE, mode='a', newline='', encoding='utf-8') as f:
                                    writer = csv.writer(f)
                                    writer.writerow([current_date, mcu_time, temp, press, hum])
                                    
    except serial.SerialException as e:
        print(f"\n[ERROR]: Failed to open or read port {SERIAL_PORT}.")
        print(f"Details: {e}")
        print("Check your board connection or port permissions (e.g., sudo chmod 666 /dev/ttyACM0).")
    except KeyboardInterrupt:
        print("\n[*] Logging successfully stopped by user.")

if __name__ == '__main__':
    main()