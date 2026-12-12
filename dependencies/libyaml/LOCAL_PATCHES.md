Local patches of libyaml in GUCEF
================================

The vendored libyaml (0.2.6, source of https://github.com/yaml/libyaml dated 2023-04-23) differs from upstream in this
place, marked with a `DV edit` comment:

1. **Exported API on GCC** (`include/yaml.h`, the definition of `YAML_DECLARE`): a branch for GCC 4 or later outside
   Windows defines `YAML_DECLARE(type)` as `__attribute__ ((__visibility__("default"))) type`, except with
   `YAML_DECLARE_STATIC`. Upstream defines it as the plain type there. GUCEF compiles with `-fvisibility=hidden`, so the
   API has to be marked to be exported. With GCC before version 4 the branch leaves `YAML_DECLARE` undefined.
   Marker: `# if ( __GNUC__ >= 4 )/* DV edit: for later GCC versions we have to explicitly export */`

Users: `plugins/CORE/dstorepluginYAML`.
