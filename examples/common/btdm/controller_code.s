.section .rodata
    .global CONTROLLER_CODE_REVC_BASE
    .global CONTROLLER_CODE_REVC_END

CONTROLLER_CODE_REVC_BASE:
    .incbin "controller_code_revc"
CONTROLLER_CODE_REVC_END:
