In the Linux/Unix nm command output, the single-letter symbol types indicate the section of the binary where a symbol is stored and whether it is local or global.

The Core Rule: Uppercase vs. Lowercase

• Uppercase (e.g., T, D, B): The symbol is global (external). It is visible to other object files during linking.
• Lowercase (e.g., t, d, b): The symbol is local (static). It is only visible inside the file where it was defined (e.g., declared with the static keyword in C/C++).

Most Common Symbol Classes


Symbol	Section / Type	Meaning & Example
T / t
	Text (Code)	Executable code (functions). T is a normal global function; t is a static function.
D / d
	Data (Initialized)	Global or static variables initialized to a non-zero value (e.g., int x = 5;).
B / b
	BSS (Uninitialized)	Global or static variables that are uninitialized or initialized to zero (e.g., int x; or int x = 0;).
R / r
	Read-Only Data	Constants that cannot be modified at runtime (e.g., const int x = 10; or string literals).
U
	Undefined	The symbol is referenced in this file, but defined elsewhere (e.g., an external library function like printf). Always uppercase.
C
	Common	Uninitialized global data that has not yet been allocated to a specific section (often merged by the linker). Always uppercase.


Less Common & Special Symbols

• W / w (Weak Symbol): A global symbol that can be overridden by a normal global symbol of the same name without causing a linker error. (W is defined; w is undefined/unreferenced).
• V / v (Weak Object): Similar to W/w, but specifically used for weak data objects (common in C++ templates and vtables).
• A (Absolute): The symbol’s value is fixed and will not be changed by further linking (often hardware register addresses or linker script constants).
• N (Debugging): A debugging symbol.
• i (Indirect): A function that resolves its actual implementation at runtime (used by GNU indirect functions/IFUNC).
• ? (Unknown): The symbol type is unknown or specific to a proprietary object file format.
If you're troubleshooting a specific build, share the nm output line or the linker error you're seeing, and I can help diagnose what's going wrong.
