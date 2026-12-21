"""Compile USA code and check placements without certifying or emitting a USA ROM."""
import region_build as rb


def main():
    out = rb.ROOT / 'build/regions/usa'
    out.mkdir(parents=True, exist_ok=True)
    rb.run(['make', 'REGION=eu', 'BUILD=build', 'NAME=shiningsoul2_eu',
            'NM_FLAGS=', 'compare'], out / 'eu-compare.log')
    symbols, eu = rb.linked_symbols_and_fragments(
        rb.ROOT / 'shiningsoul2_eu.elf', rb.ROOT / 'build/src')
    variant = rb.variant_build('usa')[3]
    # Only interval lengths are used. Never link or publish placeholder bytes.
    space = bytes(rb.load_profiles()['usa']['size'])
    moved, _, _ = rb.relocated_fragments('usa', eu, [], space, symbols, variant)
    local, _, _ = rb.region_only_fragments('usa', space, out)
    spans = rb.validate_intervals(moved + local, len(space))
    print(f'{len(moved)} mapped functions, {len(local)} USA-only, '
          f'{len(spans)} non-overlapping placements. USA bytes NOT verified.')


if __name__ == '__main__':
    main()
