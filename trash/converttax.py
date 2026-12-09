import argparse
import json
import sys
from pathlib import Path

BASE_DIR = Path(__file__).resolve().parent
ATTRIBUTION = "TaxAtlas.io (https://taxatlas.io) - CC BY 4.0 (https://creativecommons.org/licenses/by/4.0/)"
DEFAULT_OUTPUT = "vat_rates.json"


def is_taxatlas(path):
    try:
        data = json.loads(path.read_text(encoding="utf-8"))
    except (json.JSONDecodeError, UnicodeDecodeError, OSError):
        return False
    return isinstance(data, dict) and "countries" in data


def detect_input(output_name):
    for path in sorted(BASE_DIR.glob("*.json")):
        if path.name != output_name and is_taxatlas(path):
            return path
    return None


def resolve_input(arg, output_name):
    if arg:
        return Path(arg)
    found = detect_input(output_name)
    if found:
        return found
    typed = input("Path to the TaxAtlas JSON file: ").strip().strip('"')
    return Path(typed)


def main():
    parser = argparse.ArgumentParser(description="Extract country VAT rates from a TaxAtlas JSON file")
    parser.add_argument("input", nargs="?", help="TaxAtlas JSON file (auto-detected if omitted)")
    parser.add_argument("-o", "--output", default=DEFAULT_OUTPUT, help="Output file name")
    args = parser.parse_args()

    input_path = resolve_input(args.input, args.output)
    if not input_path.is_absolute() and not input_path.exists():
        input_path = BASE_DIR / input_path
    if not input_path.exists():
        print(f"File not found: {input_path}")
        sys.exit(1)

    source = json.loads(input_path.read_text(encoding="utf-8"))
    generated = str(source.get("generated", ""))
    year = int(generated[:4]) if generated[:4].isdigit() else None

    countries = [
        {"country": item["country"], "vat_rate": item.get("vat_rate")}
        for item in source["countries"]
    ]

    result = {
        "metadata": {
            "year_fetched": year,
            "attribution": ATTRIBUTION,
        },
        "countries": countries,
    }

    output_path = Path(args.output)
    if not output_path.is_absolute():
        output_path = BASE_DIR / output_path
    output_path.write_text(json.dumps(result, indent=2, ensure_ascii=False), encoding="utf-8")
    print(f"Wrote {len(countries)} countries to {output_path.name}")


if __name__ == "__main__":
    main()