# CRTP Design Patterns in Modern C++

Source code accompanying the works by V. Boublik (National University of Kyiv-Mohyla Academy):
  ## Publications
- *Design Patterns: From CRTP to Deducing This in Modern C++*. Preprint, Zenodo, 2026.
  DOI: [10.5281/zenodo.21191115](https://doi.org/10.5281/zenodo.21191115)
- *Design Patterns: On the Expressiveness Limits of CRTP-Based Tuple Infrastructures under
  Runtime Conditions*. Preprint, Zenodo, 2026 (extended version of the TAAPSD 2026 theses).
  DOI: [10.5281/zenodo.24118157](https://doi.org/10.5281/zenodo.24118157)
- *Participant Collection Patterns in Modern C++: Expression Problem and Composition Root*.
  Preprint, Zenodo, 2026 (continues the previous preprint; code in `collections/` and `lexi/`).
  DOI: [10.5281/zenodo.25008869](https://doi.org/10.5281/zenodo.25008869)
- Boublik V. V., Zymovets R. O. *Lambda meta-expressions in modern C++*. Preprint, Zenodo, 2026.
  [doi:10.5281/zenodo.21325708](https://doi.org/10.5281/zenodo.21325708)
- Boublik V. V., Zymovets R. O. *Functional metaprogramming with lambda meta-expressions in modern C++*. Preprint, Zenodo, 2026.
  [doi:10.5281/zenodo.24444506](https://doi.org/10.5281/zenodo.24444506)

## Files

| File | What it is |
|---|---|
| `CRTP.cpp` | GoF patterns implemented via virtual functions, CRTP and deducing this (C++23) |
| `static_reports.cpp` | tuple + fold vs variant + visit: the example from the TAAPSD theses and talk, with a new operation (`Save`) and a new type (`XmlReport`, commented out) |
| `benchmark.cpp` | Dispatch benchmark: seven approaches (incl. type erasure and `std::function`), compile-time and runtime composition |
| `ep_demo/` | Expression Problem demo with separate compilation: which extensions need recompiling old code (virtual, variant, type erasure, tuple with external overloads). Run `build.bat` (Windows) or `bash build.sh` (Linux/Mac/Codespaces) |
| `collections/` | Collections of pattern participants: the virtual collection and why CRTP / deducing this lose it; a tuple of lambdas; `overloaded` visitors, merging branch sets (cf. Garrigue, FOSE 2000), generic operations over any `std::variant`; dependency injection with four composition roots; C++26 reflection generating the type list and factory registries (`5_reflection_reports.cpp`, GCC 16.1+ with `-freflection`). Run `bash build.sh` or `build.bat` (`-DSHOW_ERRORS` shows the expected compile errors) |
| `lexi/` | A running example after the GoF case study (Lexi document editor): one document model, two operations (draw, spell check), five mechanisms — GoF hierarchy with Composite and Visitor; static pipeline and toolbar (deducing this, tuple); recursive `std::variant` with `overloaded` lambdas and open recursion via `this auto self`; type erasure with a factory registry (composition root) and an undo history in `std::function`; C++26 reflection (`5_reflection.cpp`). Run `bash build.sh` |
| [`BENCHMARK.md`](BENCHMARK.md) | Benchmark description, results and open questions |

Requires C++23 (GCC 14+, Clang 18+ or MSVC 19.32+).

## Discussion

Results on other compilers and CPUs, criticism of the methodology and counter-examples
are very welcome: please use **Discussions** or open an **Issue**.

## License

MIT
