# meshoptimizer

The mesh simplifier of meshoptimizer 1.3 (Arseny Kapoulkine), MIT licence, see `LICENSE.md`. Upstream: https://github.com/zeux/meshoptimizer

Vendored are the header, the simplifier and the allocator it uses, unmodified. The other parts of the library (vertex cache, codecs, meshlets)
are not here: GUCEF code that calls a function whose source is missing does not link. The vendored version is recorded in `dependencies/README.txt`.

- Built as: static library, all platforms. C++98 suffices.
- Used by: `tools/AssetConverterLib` (`CMeshSimplifier`).
