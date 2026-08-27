.section .rodata
    .global DSP_CODE_ROM_BASE
    .global DSP_CODE_ROM_END

DSP_CODE_ROM_BASE:
    .incbin "dsp_code_rom"
DSP_CODE_ROM_END:
