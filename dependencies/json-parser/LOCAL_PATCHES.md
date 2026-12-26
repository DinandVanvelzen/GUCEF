Local patches of json-parser in GUCEF
=====================================

`json.c` differs from the upstream version it was taken from in these places, each marked with a
`GUCEF local patch` or `DV edit` comment:

1. **Literal bounds** (`json_parse_ex`, cases `'t'`, `'f'` and `'n'`): the checks were `(end - state.ptr) < 3`
   for `true` and `null` and `< 4` for `false`, one byte short: a text that ends inside a literal (`[tru`, `[fals`,
   `[nul`) made the parser read the byte after the end of the text. The checks are now `<= 3` and `<= 4`, so the
   whole literal must lie within the text. The DStore JSON plugin passes buffers of exactly the text length, so the
   read went past the heap block (found with AddressSanitizer through the `gucef.table.schema` key of a parquet
   footer).
2. **Number flags** (`json_parse_ex`, start of a number in the second pass): `flag_num_got_decimal` was not
   reset with the other number flags. After any number with a fraction, an integer too large for `Int64` (which
   the parser continues as a double) took its remaining digits as a fraction and came out ten or more times too
   small. The flag is now reset with the others.
3. **Doubles read with strtod** (`json_parse_ex`, end of a number, `DV edit`): the parser built a double from digits with
   floating point arithmetic (integer part, plus fraction divided by a power of ten, times a power of ten for the exponent), which is
   not correctly rounded: `0.30000000000000004` and `5e-324` did not come back as the double that was written. A double is now
   converted from the text of the number with `strtod` (the `.` swapped for the decimal separator of the current locale first), so
   json-builder output, which writes the shortest text that reads back, round-trips bit-identical. Upstream has the same arithmetic.

4. **Surrogate pairs** (`json_parse_ex`, `\u` escapes, `DV edit`): the offset of a character above U+FFFF was combined with
   `|` where the sum is needed, so U+20000 came out as U+10000. Upstream (master) has the same fix. Half a pair is an
   error; upstream takes any second escape as the second half.

Known and left as it is, the DStore plugin `dstorepluginJSONPARSER` deals with each before the text gets to the parser:

- The parser takes more than JSON: trailing commas, a `-` without digits, raw control characters and unknown escapes in
  strings, bytes that are not UTF-8, and anything after a null byte. The plugin only hands over text which
  `CJsonSyntaxValidator` finds strictly valid. Upstream (master) is as lenient.
- Half a surrogate pair is an error (item 4). The plugin replaces the escape of half a pair by U+FFFD.
- A string holding an embedded `\u0000` escape would be cut at that character on its way to the GUCEF string classes,
  which are zero terminated (the parser itself keeps the full length in `u.string.length`). The plugin reads the escape
  as U+FFFD. Callers that must keep such strings need another route.

Another user of this parser has to do the same.

Tests: `TestJsonDataNodeFidelity.cpp` of `gucefCORE_TestApp` (every truncation of the three literals in four
contexts, run under AddressSanitizer as well; integers beyond `Int64` after numbers with a fraction),
`TestJsonCodecConformance.cpp` of the same application (valid and invalid documents for every JSON codec) and
`TestParquetHardening.cpp` of `tablecodecpluginPARQUET_TestApp` (table schema keys that are not strict JSON).
