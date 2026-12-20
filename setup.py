import json
from pathlib import Path
import sys


def main():
    app_name = "ccc"

    home = Path.home()
    path = home / ".local" / "share" / app_name 
    path.mkdir(parents=True, exist_ok=True)
    file_path = path / f"{app_name}.json"

    if file_path.exists():
        while True:
            print("--- File Already Exists ---")
            decision = input("Do you want to continue? ")

            match decision.lower().strip():
                case "y" | "yes":
                    print("Okay!")
                    break

                case "n" | "no":
                    print("Goodbye!")
                    sys.exit(0)

                case _:
                    print("Unknown entry")
    else: 
        print("Creating the file...")
        file_path.touch()


    print(f"File is located under {file_path}")

    metadata = {
        "authors": ["yok1rai"],
        "license": "MIT",
        "title": app_name,
        "version": "1.0.3",
        "under_development": True
    }
    with file_path.open("r+", encoding="utf-8") as file: 
        try:
            if file_path.stat().st_size != 0: 
                existing_data = json.load(file)
        except json.JSONDecodeError: 
            print("Warning: Existing JSON File is invalid?")
            decision = input("Do you want to continue? ")
            while True: 
                match decision.strip().lower(): 
                    case "y" | "yes": 
                        print("Overwriting!")
                        break 
                    case "n" | "no": 
                        print("Okay, goodbye!")
                        sys.exit(0) 
                    case _: 
                        print("Unknown option")
                        continue
        finally:
            print("Writing the file...")
            file.seek(0)
            json.dump(metadata, file, indent=4)
            file.truncate()
            print(f"File is written under {file_path}")



if __name__ == "__main__":
    main()
