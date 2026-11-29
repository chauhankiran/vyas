# Vyas development rules

- Indent C code with four spaces per level. Put opening braces on the same line as the function signature, control statement, or type declaration.
- Implement the kernel, services, and native UI in C. Keep assembly, linker scripts, and build glue limited to work that needs them. Lua is a candidate for the app API.
- Build core OS components in this repository. Before integrating a specialized dependency such as FFmpeg, document its purpose, version, license and distribution obligations, target compatibility, and size and performance impact.
- Keep architecture-specific startup and device access under the appropriate architecture or driver directory.
- Measure release size, idle RAM, and boot time as those metrics become available. Record the target and measurement method. Keep host build requirements separate from device requirements.
- Expose documented APIs with explicit permissions and predictable resource lifetimes. Give apps managed handles for OS resources and keep native app code isolated from the kernel and other apps.
- Support user choice of themes, icon packs, launchers, and app sources through documented interfaces. Keep installation policy under the user's control.
- Work in small milestones. Document how to reproduce each milestone and verify it at its normal entry point.
