; The pointers of the Microsoft Layer for Unicode's thunks (the *_Ptr in .data$_<dll>_<function>, see RuntimeLibrary.cpp)
; start at a 16-byte boundary in the language versions' originals, 4 bytes behind the end of .data there. The
; unicows.lib we link aligns them to 4; this empty section, which sorts in front of them, aligns them to 16. It adds no
; bytes of its own. Without .model: that gives the object an empty .text aligned to 4, which moves the thunks behind it.
.386
UNICOWS_PTR_ALIGN SEGMENT ALIGN(16) PUBLIC 'DATA' ALIAS(".data$_")
UNICOWS_PTR_ALIGN ENDS
END
