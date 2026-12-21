def min_instructions(barcode: str) -> int:
    n = len(barcode)

    for length in range(1, n + 1):
        # Record the known color for each repeating instruction position.
        colors = [None] * length
        works = True

        for i, color in enumerate(barcode):
            if color == "?":
                continue

            slot = i % length
            if colors[slot] is not None and colors[slot] != color:
                works = False
                break

            colors[slot] = color

        if works:
            return length

    return n  # The full barcode always works.


def main() -> None:
    with open("input.txt", encoding="utf-8") as f:
        barcodes = [line.strip() for line in f if line.strip()]

    total = sum(min_instructions(barcode) for barcode in barcodes)
    print(total)


if __name__ == "__main__":
    main()
