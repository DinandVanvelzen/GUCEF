Local patches of json-builder in GUCEF
======================================

`json-builder.c` differs from the upstream version it was taken from in these places, each marked with a `DV edit`
comment:

1. **Doubles written as the shortest text that reads back** (the added `dbl_to_shortest_text()`, and the `json_double`
   cases of `json_measure_ex()` and `json_serialize_ex()`): upstream writes doubles with `"%g"` (6 significant digits),
   which loses precision: `0.1234567` came back as `0.123457` and `1234567.0` as `1.23457e+06`. A double is written as
   the shortest of `%.15g`, `%.16g` and `%.17g` that reads back bit-identical with `strtod` (what JavaScript, Python and
   serde_json produce). The read-back check parses the text as `sprintf` wrote it, before the `,` to `.` locale fix of
   the serializer, so it works in a locale that uses `,` as decimal separator. Non-finite values are written as before
   (`inf`, `-inf`, `nan`, `-nan` with `.0` appended, which is not valid JSON). Upstream (1.0 / master) has the same code
   and no fix. Markers: `/* DV edit: json-builder wrote doubles with "%g" (6 significant digits), which loses precision: 0.1234567 came back as`
   at the function, and `/* DV edit: shortest round-trip text, see dbl_to_shortest_text() */` in the measure and the
   serialize code.

The reading side of the round trip is item 3 of `dependencies/json-parser/LOCAL_PATCHES.md`.

Users: `plugins/CORE/dstorepluginJSONPARSER`.
