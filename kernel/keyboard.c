#include "keyboard.h"
#include "io.h"

#define TECLADO_STATUS 0x64
#define TECLADO_DADOS  0x60

/* Mapa de scancodes (conjunto 1, layout US) sem Shift.
 * 0 = tecla que a gente ignora (F1, Ctrl, setas...). */
static const char mapa_normal[128] = {
    0, 27, '1','2','3','4','5','6','7','8','9','0','-','=','\b','\t',
    'q','w','e','r','t','y','u','i','o','p','[',']','\n',0,'a','s',
    'd','f','g','h','j','k','l',';','\'','`',0,'\\','z','x','c','v',
    'b','n','m',',','.','/',0,'*',0,' ',0,0,0,0,0,0,
    0,0,0,0,0,0,0,'7','8','9','-','4','5','6','+','1',
    '2','3','0','.',0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
};

static const char mapa_shift[128] = {
    0, 27, '!','@','#','$','%','^','&','*','(',')','_','+','\b','\t',
    'Q','W','E','R','T','Y','U','I','O','P','{','}','\n',0,'A','S',
    'D','F','G','H','J','K','L',':','"','~',0,'|','Z','X','C','V',
    'B','N','M','<','>','?',0,'*',0,' ',0,0,0,0,0,0,
    0,0,0,0,0,0,0,'7','8','9','-','4','5','6','+','1',
    '2','3','0','.',0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
};

static int shift_pressionado;
static int caps_ligado;

int teclado_tem_tecla(void)
{
    return inb(TECLADO_STATUS) & 0x01;
}

char teclado_ler_char(void)
{
    unsigned char sc = inb(TECLADO_DADOS);

    /* Bit 7 ligado = tecla soltada. So interessa Shift soltando. */
    if (sc & 0x80) {
        unsigned char solta = sc & 0x7F;
        if (solta == 0x2A || solta == 0x36)
            shift_pressionado = 0;
        return 0;
    }
    if (sc == 0x2A || sc == 0x36) { /* Shift esquerdo/direito */
        shift_pressionado = 1;
        return 0;
    }
    if (sc == 0x3A) { /* Caps Lock */
        caps_ligado = !caps_ligado;
        return 0;
    }

    char c = shift_pressionado ? mapa_shift[sc] : mapa_normal[sc];
    if (caps_ligado && c >= 'a' && c <= 'z')
        c = (char)(c - 'a' + 'A');
    else if (caps_ligado && c >= 'A' && c <= 'Z' && shift_pressionado)
        c = (char)(c - 'A' + 'a');
    return c;
}
