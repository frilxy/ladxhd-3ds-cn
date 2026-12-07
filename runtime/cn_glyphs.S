/* Assembled on both SDL host and 3DS; no ROM/SD assets are embedded. */
.section .rodata
.balign 4
.global ladx_cn_glyphs
ladx_cn_glyphs:
.incbin CN_GLYPHS_FILE
#if defined(__ELF__) && !defined(__arm__)
.section .note.GNU-stack,"",@progbits
#endif
