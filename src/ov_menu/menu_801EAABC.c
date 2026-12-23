#include "common.h"

typedef struct { s16 x, y, w, h; u8 p[0x4088]; } Db_hAABC;
extern void func_800DC8C8_hAABC(void) asm("func_800DC8C8");
extern void func_800DC8E8_hAABC(char *, s32) asm("func_800DC8E8");
extern s32 D_801F3C78_hAABC asm("D_801F3C78");
extern Db_hAABC D_8007EE88_hAABC[2] asm("D_8007EE88");
/* Set the memory card screen's message lines for state id. */
void func_801EAABC(s32 id) {
    s32 base = 0x20;
    Db_hAABC *d;

    func_800DC8C8_hAABC();
    switch (id) {
    case 0x00:
        func_800DC8E8_hAABC("\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xC9\x83\x66\x81\x5B\x83\x5E\x82\xF0", 0x64); /* メモリーカードにデータを */
        func_800DC8E8_hAABC("\x83\x5A\x81\x5B\x83\x75\x82\xB5\x82\xDC\x82\xB7\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x65); /* セーブします */
        func_800DC8E8_hAABC("\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xA9\x82\xE7\x83\x66\x81\x5B\x83\x5E", 0x66); /* メモリーカードからデータ */
        func_800DC8E8_hAABC("\x82\xF0\x83\x8D\x81\x5B\x83\x68\x82\xB5\x82\xDC\x82\xB7\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x67); /* をロードします */
        func_800DC8E8_hAABC("\x83\x66\x81\x5B\x83\x5E\x82\xF0\x95\xCA\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B", 0x68); /* データを別のメモリーカー */
        func_800DC8E8_hAABC("\x83\x68\x82\xC9\x83\x52\x83\x73\x81\x5B\x82\xB5\x82\xDC\x82\xB7\x81\x40\x81\x40\x81\x40\x81\x40", 0x69); /* ドにコピーします */
        func_800DC8E8_hAABC("\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xA9\x82\xE7\x83\x66\x81\x5B\x83\x5E", 0x6A); /* メモリーカードからデータ */
        func_800DC8E8_hAABC("\x82\xF0\x8F\xC1\x8B\x8E\x82\xB5\x82\xDC\x82\xB7\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x6B); /* を消去します */
        /* fall through */
    case 0x01:
        func_800DC8E8_hAABC("\x8E\x67\x97\x70\x82\xB7\x82\xE9\x8D\xB7\x8D\x9E\x8C\xFB\x82\xF0\x91\x49\x91\xF0\x82\xB5\x82\xC4", base + 0x20); /* 使用する差込口を選択して */
        func_800DC8E8_hAABC("\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x21); /* ください */
        func_800DC8E8_hAABC("\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x81\x40", base + 0x22); /* メモリーカード差込口１ */
        func_800DC8E8_hAABC("\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x81\x40", base + 0x23); /* メモリーカード差込口２ */
        break;
    case 0x02:
        func_800DC8E8_hAABC("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xF0", base + 0x20); /* 差込口１のメモリーカードを */
        func_800DC8E8_hAABC("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xF0", base + 0x21); /* 差込口２のメモリーカードを */
        func_800DC8E8_hAABC("\x83\x60\x83\x46\x83\x62\x83\x4E\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7", base + 0x22); /* チェックしています */
        func_800DC8E8_hAABC("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x81\x41\x82\x51\x8B\xA4\x82\xC9\x83\x81\x83\x82\x83\x8A\x81\x5B", base + 0x23); /* 差込口１、２共にメモリー */
        func_800DC8E8_hAABC("\x83\x4A\x81\x5B\x83\x68\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x24); /* カード、 */
        func_800DC8E8_hAABC("\x83\x52\x83\x93\x83\x67\x83\x8D\x81\x5B\x83\x89\x82\xCC\x94\xB2\x82\xAB\x8D\xB7\x82\xB5\x8B\x79", base + 0x25); /* コントローラの抜き差し及 */
        func_800DC8E8_hAABC("\x82\xD1\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x26); /* び、 */
        func_800DC8E8_hAABC("\x83\x66\x83\x42\x83\x58\x83\x4E\x83\x4A\x83\x6F\x81\x5B\x82\xF0\x8A\x4A\x82\xAF\x82\xC8\x82\xA2", base + 0x27); /* ディスクカバーを開けない */
        func_800DC8E8_hAABC("\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x28); /* でください */
        break;
    case 0x10:
        func_800DC8E8_hAABC("\x83\x74\x83\x40\x83\x43\x83\x8B\x82\xF0\x91\x49\x91\xF0\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3", base + 0x20); /* ファイルを選択してくださ */
        func_800DC8E8_hAABC("\x82\xA2\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x21); /* い */
        func_800DC8E8_hAABC("\x91\xBC\x82\xCC\x83\x51\x81\x5B\x83\x80\x82\xCC\x83\x66\x81\x5B\x83\x5E\x82\xC5\x82\xB7\x81\x40", base + 0x22); /* 他のゲームのデータです */
        func_800DC8E8_hAABC("\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x23); /*  */
        func_800DC8E8_hAABC("\x82\x85\x82\x8D\x82\x90\x82\x94\x82\x99\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x24); /* ｅｍｐｔｙ */
        break;
    case 0x11:
        func_800DC8E8_hAABC("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xC9", base + 0x20); /* 差込口１のメモリーカードに */
        func_800DC8E8_hAABC("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xC9", base + 0x21); /* 差込口２のメモリーカードに */
        func_800DC8E8_hAABC("\x83\x5A\x81\x5B\x83\x75\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81\x42", base + 0x22); /* セーブしています。 */
        func_800DC8E8_hAABC("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x81\x41\x82\x51\x8B\xA4\x82\xC9\x83\x81\x83\x82\x83\x8A\x81\x5B", base + 0x23); /* 差込口１、２共にメモリー */
        func_800DC8E8_hAABC("\x83\x4A\x81\x5B\x83\x68\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x24); /* カード、 */
        func_800DC8E8_hAABC("\x83\x52\x83\x93\x83\x67\x83\x8D\x81\x5B\x83\x89\x82\xCC\x94\xB2\x82\xAB\x8D\xB7\x82\xB5\x8B\x79", base + 0x25); /* コントローラの抜き差し及 */
        func_800DC8E8_hAABC("\x82\xD1\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x26); /* び、 */
        func_800DC8E8_hAABC("\x83\x66\x83\x42\x83\x58\x83\x4E\x83\x4A\x83\x6F\x81\x5B\x82\xF0\x8A\x4A\x82\xAF\x82\xC8\x82\xA2", base + 0x27); /* ディスクカバーを開けない */
        func_800DC8E8_hAABC("\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x28); /* でください */
        break;
    case 0x12:
        func_800DC8E8_hAABC("\x88\xC8\x91\x4F\x82\xCC\x83\x74\x83\x40\x83\x43\x83\x8B\x93\xE0\x97\x65\x82\xCD\x8F\xC1\x82\xA6\x82\xC4", base + 0x20); /* 以前のファイル内容は消えて */
        func_800DC8E8_hAABC("\x82\xB5\x82\xDC\x82\xA2\x82\xDC\x82\xB7\x82\xAA\x81\x41\x82\xE6\x82\xEB\x82\xB5\x82\xA2\x82\xC5\x82\xB7\x82\xA9\x81\x48", base + 0x21); /* しまいますが、よろしいですか？ */
        break;
    case 0x20:
        func_800DC8E8_hAABC("\x83\x74\x83\x40\x83\x43\x83\x8B\x82\xF0\x91\x49\x91\xF0\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3", base + 0x20); /* ファイルを選択してくださ */
        func_800DC8E8_hAABC("\x82\xA2\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x21); /* い */
        func_800DC8E8_hAABC("\x91\xBC\x82\xCC\x83\x51\x81\x5B\x83\x80\x82\xCC\x83\x66\x81\x5B\x83\x5E\x82\xC5\x82\xB7\x81\x40", base + 0x22); /* 他のゲームのデータです */
        func_800DC8E8_hAABC("\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x23); /*  */
        func_800DC8E8_hAABC("\x83\x66\x81\x5B\x83\x5E\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x81\x42\x81\x40\x81\x40", base + 0x24); /* データがありません。 */
        func_800DC8E8_hAABC("\x82\xB1\x82\xCC\x83\x66\x81\x5B\x83\x5E\x82\xCD\x81\x41\x8A\xF9\x82\xC9\x8B\xAD\x82\xAD\x82\xC4", base + 0x28); /* このデータは、既に強くて */
        func_800DC8E8_hAABC("\x83\x52\x83\x93\x83\x65\x83\x42\x83\x6A\x83\x85\x81\x5B\x82\xB3\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81\x42", base + 0x29); /* コンティニューされています。 */
        func_800DC8E8_hAABC("\x82\xB1\x82\xCC\x83\x66\x81\x5B\x83\x5E\x82\xCD\x81\x41\x83\x52\x83\x93\x83\x76\x83\x8A\x81\x5B", base + 0x2A); /* このデータは、コンプリー */
        func_800DC8E8_hAABC("\x83\x67\x82\xB3\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81\x42", base + 0x2B); /* トされています。 */
        break;
    case 0x21:
        func_800DC8E8_hAABC("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xA9", base + 0x20); /* 差込口１のメモリーカードか */
        func_800DC8E8_hAABC("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xA9", base + 0x21); /* 差込口２のメモリーカードか */
        func_800DC8E8_hAABC("\x82\xE7\x83\x8D\x81\x5B\x83\x68\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7", base + 0x22); /* らロードしています */
        func_800DC8E8_hAABC("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x81\x41\x82\x51\x8B\xA4\x82\xC9\x83\x81\x83\x82\x83\x8A\x81\x5B", base + 0x23); /* 差込口１、２共にメモリー */
        func_800DC8E8_hAABC("\x83\x4A\x81\x5B\x83\x68\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x24); /* カード、 */
        func_800DC8E8_hAABC("\x83\x52\x83\x93\x83\x67\x83\x8D\x81\x5B\x83\x89\x82\xCC\x94\xB2\x82\xAB\x8D\xB7\x82\xB5\x8B\x79", base + 0x25); /* コントローラの抜き差し及 */
        func_800DC8E8_hAABC("\x82\xD1\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x26); /* び、 */
        func_800DC8E8_hAABC("\x83\x66\x83\x42\x83\x58\x83\x4E\x83\x4A\x83\x6F\x81\x5B\x82\xF0\x8A\x4A\x82\xAF\x82\xC8\x82\xA2", base + 0x27); /* ディスクカバーを開けない */
        func_800DC8E8_hAABC("\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x28); /* でください */
        break;
    case 0x30:
        func_800DC8E8_hAABC("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCD", base + 0x20); /* 差込口１のメモリーカードは */
        func_800DC8E8_hAABC("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCD", base + 0x21); /* 差込口２のメモリーカードは */
        func_800DC8E8_hAABC("\x83\x74\x83\x48\x81\x5B\x83\x7D\x83\x62\x83\x67\x82\xB3\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB9\x82\xF1\x81\x42", base + 0x22); /* フォーマットされていません。 */
        func_800DC8E8_hAABC("\x83\x74\x83\x48\x81\x5B\x83\x7D\x83\x62\x83\x67\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48", base + 0x23); /* フォーマットしますか？ */
        break;
    case 0x31:
        func_800DC8E8_hAABC("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xF0", base + 0x20); /* 差込口１のメモリーカードを */
        func_800DC8E8_hAABC("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xF0", base + 0x21); /* 差込口２のメモリーカードを */
        func_800DC8E8_hAABC("\x83\x74\x83\x48\x81\x5B\x83\x7D\x83\x62\x83\x67\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7", base + 0x22); /* フォーマットしています */
        func_800DC8E8_hAABC("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x81\x41\x82\x51\x8B\xA4\x82\xC9\x83\x81\x83\x82\x83\x8A\x81\x5B", base + 0x23); /* 差込口１、２共にメモリー */
        func_800DC8E8_hAABC("\x83\x4A\x81\x5B\x83\x68\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x24); /* カード、 */
        func_800DC8E8_hAABC("\x83\x52\x83\x93\x83\x67\x83\x8D\x81\x5B\x83\x89\x82\xCC\x94\xB2\x82\xAB\x8D\xB7\x82\xB5\x8B\x79", base + 0x25); /* コントローラの抜き差し及 */
        func_800DC8E8_hAABC("\x82\xD1\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x26); /* び、 */
        func_800DC8E8_hAABC("\x83\x66\x83\x42\x83\x58\x83\x4E\x83\x4A\x83\x6F\x81\x5B\x82\xF0\x8A\x4A\x82\xAF\x82\xC8\x82\xA2", base + 0x27); /* ディスクカバーを開けない */
        func_800DC8E8_hAABC("\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x28); /* でください */
        func_800DC8E8_hAABC("", base + 0x29); /*  */
        break;
    case 0x40:
        func_800DC8E8_hAABC("\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xC9", base + 0x20); /* メモリーカード差込口１に */
        func_800DC8E8_hAABC("\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xC9", base + 0x21); /* メモリーカード差込口２に */
        func_800DC8E8_hAABC("\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xAA", base + 0x22); /* メモリーカードが */
        func_800DC8E8_hAABC("\x82\xB3\x82\xB3\x82\xC1\x82\xC4\x82\xA2\x82\xDC\x82\xB9\x82\xF1\x81\x42", base + 0x23); /* ささっていません。 */
        D_801F3C78_hAABC = 0;
        break;
    case 0x41:
        func_800DC8E8_hAABC("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x20); /* 差込口１のメモリーカードの */
        func_800DC8E8_hAABC("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x21); /* 差込口２のメモリーカードの */
        func_800DC8E8_hAABC("\x83\x5A\x81\x5B\x83\x75\x82\xC9\x8E\xB8\x94\x73\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81\x42", base + 0x22); /* セーブに失敗しました。 */
        func_800DC8E8_hAABC("\x8D\xC4\x93\x78\x82\xE2\x82\xE8\x82\xC8\x82\xA8\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x42", base + 0x23); /* 再度やりなおしてください。 */
        D_801F3C78_hAABC = 0;
        break;
    case 0x42:
        func_800DC8E8_hAABC("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x20); /* 差込口１のメモリーカードの */
        func_800DC8E8_hAABC("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x21); /* 差込口２のメモリーカードの */
        func_800DC8E8_hAABC("\x83\x8D\x81\x5B\x83\x68\x82\xC9\x8E\xB8\x94\x73\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81\x42", base + 0x22); /* ロードに失敗しました。 */
        func_800DC8E8_hAABC("\x8D\xC4\x93\x78\x82\xE2\x82\xE8\x82\xC8\x82\xA8\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x42", base + 0x23); /* 再度やりなおしてください。 */
        D_801F3C78_hAABC = 0;
        break;
    case 0x43:
        func_800DC8E8_hAABC("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x20); /* 差込口１のメモリーカードの */
        func_800DC8E8_hAABC("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x21); /* 差込口２のメモリーカードの */
        func_800DC8E8_hAABC("\x83\x5A\x81\x5B\x83\x75\x83\x66\x81\x5B\x83\x5E\x82\xAA\x89\xF3\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81\x42", base + 0x22); /* セーブデータが壊れています。 */
        D_801F3C78_hAABC = 0;
        break;
    case 0x50:
        func_800DC8E8_hAABC("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xC9", base + 0x20); /* 差込口１のメモリーカードに */
        func_800DC8E8_hAABC("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xC9", base + 0x21); /* 差込口２のメモリーカードに */
        func_800DC8E8_hAABC("\x83\x5A\x81\x5B\x83\x75\x83\x66\x81\x5B\x83\x5E\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB9\x82\xF1", base + 0x23); /* セーブデータがありません */
        D_801F3C78_hAABC = 0;
        break;
    case 0x60:
        func_800DC8E8_hAABC("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x20); /* 差込口１のメモリーカードの */
        func_800DC8E8_hAABC("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x21); /* 差込口２のメモリーカードの */
        func_800DC8E8_hAABC("\x83\x74\x83\x48\x81\x5B\x83\x7D\x83\x62\x83\x67\x82\xC9\x8E\xB8\x94\x73\x82\xB5\x82\xDC\x82\xB5\x82\xBD", base + 0x22); /* フォーマットに失敗しました */
        D_801F3C78_hAABC = 0;
        break;
    case 0x70:
        func_800DC8E8_hAABC("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x20); /* 差込口１のメモリーカードの */
        func_800DC8E8_hAABC("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x21); /* 差込口２のメモリーカードの */
        func_800DC8E8_hAABC("\x8B\xF3\x82\xAB\x83\x75\x83\x8D\x83\x62\x83\x4E\x82\xAA\x95\x73\x91\xAB\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7", base + 0x22); /* 空きブロックが不足しています */
        D_801F3C78_hAABC = 0;
        break;
    }
    D_8007EE88_hAABC->x = 0;
    D_8007EE88_hAABC->y = 0;
    D_8007EE88_hAABC->w = 0x280;
    D_8007EE88_hAABC->h = 0x1C0;
    d = &D_8007EE88_hAABC[1];
    d->x = 0;
    d->y = 0;
    d->w = 0x280;
    d->h = 0x1C0;
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; u32 term; } LF4_B080;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1; } LF2_B080;
extern u8 *D_1F800014_hmB080 asm("D_1F800014"); void AddPrim_hmB080(void *, void *) asm("AddPrim");
void func_801EB080(s32 bx, s32 by, s32 k, void *ot) { LF4_B080 *p; LF2_B080 *q; s32 x = bx + k * 34 + 8; s32 y = by + 0xE; if (k >= 8) { x = bx + (k - 8) * 34 + 8; y = by + 0x30; } p = (LF4_B080 *)D_1F800014_hmB080; D_1F800014_hmB080 = (u8 *)(p + 1); ((u8 *)p)[3] = 6; p->code = 0x4C; p->term = 0x55555555; p->x0 = x - 1; p->y0 = y - 1; p->x1 = x + 0x20; p->y1 = y - 1; p->x2 = x + 0x20; p->y2 = y + 0x20; p->x3 = x - 1; p->y3 = y + 0x20; p->r0 = 0xFF; p->g0 = 0xFF; p->b0 = 0xFF; AddPrim_hmB080(ot, p); q = (LF2_B080 *)D_1F800014_hmB080; D_1F800014_hmB080 = (u8 *)(q + 1); ((u8 *)q)[3] = 3; q->code = 0x40; q->x0 = x - 1; q->y0 = y + 0x20; q->x1 = x - 1; q->y1 = y - 1; q->r0 = 0xFF; q->g0 = 0xFF; q->b0 = 0xFF; AddPrim_hmB080(ot, q); }

extern s32 D_801F4B98_hmB1B8[][2] asm("D_801F4B98"); extern s32 D_801F3CB0_hmB1B8 asm("D_801F3CB0"); extern char D_801F46D0_hmB1B8[][2][0x28] asm("D_801F46D0"); char *strstr_hmB1B8(char *, char *) asm("strstr");
s32 func_801EB1B8(s32 a0) { return strstr_hmB1B8(D_801F46D0_hmB1B8[D_801F4B98_hmB1B8[a0][D_801F3CB0_hmB1B8]][D_801F3CB0_hmB1B8], "USCHRO") != 0; }

extern s32 D_801F46C8_hB224[] asm("D_801F46C8");
extern s32 D_801F3CB0_hB224 asm("D_801F3CB0");
extern s32 D_801F4B98_hB224[][2] asm("D_801F4B98");
extern char D_801F46D0_hB224[][2][40] asm("D_801F46D0");
extern char D_801F427C_hB224[] asm("D_801F427C");
extern s32 func_801EB1B8_hB224(s32) asm("func_801EB1B8");
extern u32 strtoul_hB224(char *, char **, s32) asm("strtoul");
/* First save slot number (0-14) not used by a file on the card, or -1. */
s32 func_801EB224(void) {
    s32 use[0xF];
    s32 i;

    for (i = 0xE; i >= 0; i--) {
        use[i] = 0;
    }
    for (i = 0; i < D_801F46C8_hB224[D_801F3CB0_hB224]; i++) {
        if (func_801EB1B8_hB224(i) != 0) {
            use[strtoul_hB224(&D_801F46D0_hB224[D_801F4B98_hB224[i][D_801F3CB0_hB224]][D_801F3CB0_hB224][0x12], (char **)D_801F427C_hB224, 0)] = 1;
        }
    }
    for (i = 0; i < 0xF; i++) {
        if (use[i] == 0) {
            return i;
        }
    }
    return -1;
}

typedef struct { u8 p[0x12]; char s[0x16]; } Fe_hB36C;
extern s32 D_801F46C8_hB36C[] asm("D_801F46C8");
extern s32 D_801F3CB0_hB36C asm("D_801F3CB0");
extern s32 func_801EB1B8_hB36C(s32) asm("func_801EB1B8");
extern void func_801D926C_hB36C(s32, s32, s32, s32, s32) asm("func_801D926C");
extern char *D_801F427C_hB36C asm("D_801F427C");
extern s32 D_801F4B98_hB36C[][2] asm("D_801F4B98");
extern Fe_hB36C D_801F46D0_hB36C[][2] asm("D_801F46D0");
extern u32 strtoul_hB36C(char *, char **, s32) asm("strtoul");
extern void func_801EB080_hB36C(s32, s32, s32, s32) asm("func_801EB080");
void func_801EB36C(s32 x, s32 y, s32 z, s32 w) {
    s32 i, c, dy, col;

    for (i = 0; i < D_801F46C8_hB36C[D_801F3CB0_hB36C]; i++) {
        c = i;
        dy = 0;
        col = 0x404040;
        if (i >= 8) {
            c = i - 8;
            dy = 0x22;
        }
        if (i == z) {
            col = 0x808080;
        }
        if (func_801EB1B8_hB36C(i) == 0) {
            s32 e = dy + 0xE;

            func_801D926C_hB36C(x + c * 34 + 8, y + e, 0, w, col);
        } else {
            s32 e = dy + 0xE;

            func_801D926C_hB36C(x + c * 34 + 8, y + e, strtoul_hB36C(D_801F46D0_hB36C[D_801F4B98_hB36C[i][D_801F3CB0_hB36C]][D_801F3CB0_hB36C].s, &D_801F427C_hB36C, 0) + 1, w, col);
        }
    }
    func_801EB080_hB36C(x, y, z, w);
}

typedef struct { u8 t0, t1, t2, len, r0, g0, b0, code; s16 x0, y0; u8 r1, g1, b1, p1; s16 x1, y1; u8 r2, g2, b2, p2; s16 x2, y2; u8 r3, g3, b3, p3; s16 x3, y3; } G4_hB530;
typedef struct { u8 p[0x14]; G4_hB530 *w14; } Sc_hB530;
extern void func_801D68BC_hB530(s32, s32, s32, s32, void *, s32, s32) asm("func_801D68BC");
extern s32 D_801F4000_hB530 asm("D_801F4000");
extern u8 D_801F4688_hB530 asm("D_801F4688");
extern G4_hB530 *D_1F800014_hB530 asm("D_1F800014");
extern void AddPrim_hB530(void *, void *) asm("AddPrim");
void func_801EB530(s32 x, s32 y, void *ot) {
    G4_hB530 *p[2];
    G4_hB530 *q;
    s32 i;

    func_801D68BC_hB530(x, y, D_801F4000_hB530, 0x51, ot, 0, 0x808080);
    for (i = 0; i < 2; i++) {
        do { /* FAKE: only steers register allocation */
            q = D_1F800014_hB530;
        } while (0);
        p[i] = q;
        D_1F800014_hB530 = q + 1;
        p[i]->len = 8;
        do { /* FAKE: only steers register allocation */
            p[i]->code = 0x38;
        } while (0);
        p[i]->x0 = x + 8;
        p[i]->y0 = y + i * 4 + 0xE;
        p[i]->x1 = x + (((u32)(D_801F4688_hB530 * 5) >> 2) + 8);
        p[i]->y1 = y + i * 4 + 0xE;
        p[i]->x2 = x + 8;
        p[i]->y2 = y + i * 4 + 0x12;
        p[i]->x3 = x + (((u32)(D_801F4688_hB530 * 5) >> 2) + 8);
        p[i]->y3 = y + i * 4 + 0x12;
        if (i != 0) {
            p[i]->r2 = 0xFF; p[i]->g2 = 0x6C; p[i]->b2 = 0x6C;
            p[i]->r3 = 0xFF; p[i]->g3 = 0x6C; p[i]->b3 = 0x6C;
            p[i]->r0 = 0xFF; p[i]->g0 = 0xE4; p[i]->b0 = 0xE4;
            p[i]->r1 = 0xFF; p[i]->g1 = 0xE4; p[i]->b1 = 0xE4;
        } else {
            p[0]->r0 = 0xFF; p[0]->g0 = 0x6C; p[0]->b0 = 0x6C;
            p[0]->r1 = 0xFF; p[0]->g1 = 0x6C; p[0]->b1 = 0x6C;
            p[0]->r2 = 0xFF; p[0]->g2 = 0xE4; p[0]->b2 = 0xE4;
            p[0]->r3 = 0xFF; p[0]->g3 = 0xE4; p[0]->b3 = 0xE4;
        }
        AddPrim_hB530(ot, p[i]);
    }
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801EAABC", D_801F2D04);

typedef struct { s32 w[3]; } T3_hB7C0;
extern void func_801EE910_hB7C0(s32) asm("func_801EE910");
extern s32 func_801EE950_hB7C0(s32) asm("func_801EE950");
extern void func_801EE930_hB7C0(s32) asm("func_801EE930");
extern s32 D_801F4B98_hB7C0[][2] asm("D_801F4B98");
extern s32 D_801F3CB0_hB7C0 asm("D_801F3CB0");
extern s32 D_801F44E4_hB7C0 asm("D_801F44E4");
extern u8 D_801F44B0_hB7C0[] asm("D_801F44B0");
extern s32 D_801F44BC_hB7C0 asm("D_801F44BC");
extern s32 D_801F31A4_hB7C0 asm("D_801F31A4");
extern s32 func_800DC930_hB7C0(void) asm("func_800DC930");
extern s32 D_801F3C7C_hB7C0 asm("D_801F3C7C");
extern s32 D_8007EE0C_hB7C0 asm("D_8007EE0C");
extern void func_801EBF68_hB7C0(s32, s32, s32) asm("func_801EBF68");
extern void func_80029684_hB7C0(u8 *, u8 *, ...) asm("func_80029684");
extern void func_801D68BC_hB7C0(s32, s32, s32, u16, s32, s32, s32) asm("func_801D68BC");
extern s32 D_801F4000_hB7C0 asm("D_801F4000");
extern void func_801D61CC_hB7C0(s32, s32, u8 *, s32, s32) asm("func_801D61CC");
extern void func_801D6490_hB7C0(s32, s32, u8 *, s32) asm("func_801D6490");
extern s32 *D_801F4050_hB7C0 asm("D_801F4050");
extern void func_801D5C04_hB7C0(u8 *, s32, s32, s32) asm("func_801D5C04");
extern void func_801D57C4_hB7C0(u8 *, s32, s32, s32) asm("func_801D57C4");
extern u8 D_801F2D04_hB7C0[] asm("D_801F2D04");
void func_801EB7C0(s32 x, s32 y, s32 k, s32 pri) {
    u8 buf[16];
    u8 nm[16];
    u8 b1[8], b2[8], b3[8];
    s32 i, j, a, b, sec, min, hr;
    u32 tm, mon;
    s32 lo, mid, hi;

    nm[12] = 0;
    nm[13] = 0;
    func_801EE910_hB7C0(D_801F44E4_hB7C0 + D_801F4B98_hB7C0[k][D_801F3CB0_hB7C0] * 0x180 + 0x24);
    for (i = 0; i < 12; i++) {
        nm[i] = func_801EE950_hB7C0(8);
    }
    for (i = 0; i < 3; i++) {
        D_801F44B0_hB7C0[i] = func_801EE950_hB7C0(8);
    }
    tm = func_801EE950_hB7C0(0x20);
    mon = func_801EE950_hB7C0(0x20);
    a = func_801EE950_hB7C0(8);
    b = func_801EE950_hB7C0(0x10);
    D_801F44BC_hB7C0 = func_801EE950_hB7C0(2);
    func_801EE930_hB7C0(D_801F44E4_hB7C0 + D_801F4B98_hB7C0[k][D_801F3CB0_hB7C0] * 0x180 + 0x24);
    if (D_801F44BC_hB7C0 != 0 && D_801F31A4_hB7C0 == 2) {
        return;
    }
    if (func_800DC930_hB7C0() != 0) {
        switch (D_801F3C7C_hB7C0) {
        case 0:
            D_801F3C7C_hB7C0 = 1;
            break;
        case 1:
            D_801F3C7C_hB7C0 = 2;
            break;
        }
    }
    func_801EBF68_hB7C0(x + 4, y + 0xC, D_8007EE0C_hB7C0 + 0x10);
    func_80029684_hB7C0(buf, D_801F2D04_hB7C0, a & 0xFF);
    if (D_801F44BC_hB7C0 & 1) {
        func_801D68BC_hB7C0(x + 0x130, y + 0x14, D_801F4000_hB7C0, 6, pri, 0, 0x108080);
        func_801D61CC_hB7C0(x + 0x13E, y + 0x15, buf, pri, 0x108080);
    } else {
        func_801D68BC_hB7C0(x + 0x130, y + 0x14, D_801F4000_hB7C0, 6, pri, 0, 0x808080);
        func_801D61CC_hB7C0(x + 0x13E, y + 0x15, buf, pri, 0x808080);
    }
    sec = tm / 60;
    min = sec / 60;
    sec = sec % 60;
    hr = min / 60;
    min = min % 60;
    func_801D68BC_hB7C0(x + 0x161, y + 0xE, D_801F4000_hB7C0, 0x24, pri, 0, 0x808080);
    func_80029684_hB7C0(buf, (u8 *)"%03d:%02d:%02d", hr, min, sec);
    func_801D6490_hB7C0(x + 0x181, y + 0xE, buf, pri);
    func_80029684_hB7C0(buf, (u8 *)"%9d", mon);
    lo = mon % 1000;
    mid = mon / 1000 % 1000;
    hi = mon / 1000 / 1000 % 1000;
    *(T3_hB7C0 *)buf = *(T3_hB7C0 *)"           ";
    if (mid == 0 && hi == 0) {
        func_80029684_hB7C0(b1, (u8 *)"%3d", lo);
    } else {
        func_80029684_hB7C0(b1, (u8 *)"%03d", lo);
    }
    if (hi == 0) {
        func_80029684_hB7C0(b2, (u8 *)"%3d", mid);
    } else {
        func_80029684_hB7C0(b2, (u8 *)"%03d", mid);
    }
    func_80029684_hB7C0(b3, (u8 *)"%3d", hi);
    buf[8] = b1[0];
    buf[9] = b1[1];
    buf[10] = b1[2];
    if (mid > 0 || hi > 0) {
        buf[4] = b2[0];
        buf[5] = b2[1];
        buf[6] = b2[2];
        buf[7] = ',';
        if (hi > 0) {
            buf[0] = b3[0];
            buf[1] = b3[1];
            buf[2] = b3[2];
            buf[3] = ',';
        }
    }
    func_801D6490_hB7C0(x + 0x168, y + 0x1C, buf, pri);
    func_801D68BC_hB7C0(x + 0x1C0, y + 0x1C, D_801F4000_hB7C0, 0x21, pri, 0, 0x808080);
    if (D_801F3C7C_hB7C0 >= 2) {
        j = 0;
        do {
        } while (*(u8 *)(D_801F4050_hB7C0[j++] + (s32)D_801F4050_hB7C0) <= b);
        j -= 2;
        func_801D5C04_hB7C0((u8 *)(D_801F4050_hB7C0[j] + (s32)D_801F4050_hB7C0 + 1), x + 0xC8, y + 0x26, 0x808080);
        func_801D57C4_hB7C0(nm, x + 0xC8, y + 0x10, 0x808080);
    }
}

typedef struct { s32 w0, w4; } Pr_hBD44;
extern s32 D_801F3C88_hBD44 asm("D_801F3C88");
extern s32 D_801F4474_hBD44 asm("D_801F4474");
extern s32 D_801F3C84_hBD44 asm("D_801F3C84");
extern Pr_hBD44 D_801F4490_hBD44[] asm("D_801F4490");
extern s32 D_801F4480_hBD44 asm("D_801F4480");
extern s32 D_801F4484_hBD44 asm("D_801F4484");
extern s32 D_801F4488_hBD44 asm("D_801F4488");
extern s32 D_801F4478_hBD44 asm("D_801F4478");
extern s32 func_80044DD4_hBD44() asm("func_80044DD4");
extern void func_800458F4_hBD44() asm("func_800458F4");
extern void func_8004582C_hBD44(s32) asm("func_8004582C");
extern void func_80046698_hBD44(Pr_hBD44 *, s32) asm("func_80046698");
void func_801EBD44(s32 a, s32 b, s32 c) {
    if (D_801F3C88_hBD44 != 0) {
        if (func_80044DD4_hBD44() != 0) {
            if (D_801F4474_hBD44 == 0) {
                func_800458F4_hBD44();
                D_801F4474_hBD44 = 1;
            }
        } else {
            D_801F3C84_hBD44 = 0;
            D_801F3C88_hBD44 = 0;
            D_801F4474_hBD44 = 0;
            func_8004582C_hBD44(5);
            if (a != 0xFF) {
                D_801F4490_hBD44[0].w0 = a + 0x736;
                D_801F4490_hBD44[0].w4 = D_801F4480_hBD44;
                D_801F3C84_hBD44++;
            }
            if (b != 0xFF) {
                D_801F4490_hBD44[1].w0 = b + 0x736;
                D_801F4490_hBD44[1].w4 = D_801F4484_hBD44;
                D_801F3C84_hBD44++;
            }
            if (c != 0xFF) {
                D_801F4490_hBD44[2].w0 = c + 0x736;
                D_801F4490_hBD44[2].w4 = D_801F4488_hBD44;
                D_801F3C84_hBD44++;
            }
            D_801F4478_hBD44 = D_801F3C84_hBD44;
            D_801F4490_hBD44[D_801F3C84_hBD44].w4 = 0;
            func_80046698_hBD44(D_801F4490_hBD44, 0);
        }
    }
}

extern u8 D_801F44B0_hBE98[] asm("D_801F44B0");
extern s32 D_801F3C84_hBE98 asm("D_801F3C84");
extern s32 D_801F4474_hBE98 asm("D_801F4474");
extern s32 D_801F3C7C_hBE98 asm("D_801F3C7C");
extern s32 D_801F4480_hBE98[] asm("D_801F4480");
extern void func_801EBD44_hBE98(u8, u8, u8) asm("func_801EBD44");
extern s32 func_80044DD4_hBE98() asm("func_80044DD4");
extern void func_800DC7EC_hBE98(s32, s32, s32, s32, s32) asm("func_800DC7EC");
/* Upload one waiting page per call; 0 once none are left. */
s32 func_801EBE98(void) {
    func_801EBD44_hBE98(D_801F44B0_hBE98[0], D_801F44B0_hBE98[1], D_801F44B0_hBE98[2]);
    if (D_801F3C84_hBE98 == 0) {
        return 0;
    }
    if (D_801F4474_hBE98 == 0 && func_80044DD4_hBE98() == 0 && D_801F3C7C_hBE98 >= 2) {
        func_800DC7EC_hBE98(D_801F4480_hBE98[D_801F3C84_hBE98 - 1], 0, D_801F3C84_hBE98 + 0x1C0, 0x2C0, (D_801F3C84_hBE98 - 1) << 6);
        D_801F3C84_hBE98--;
    }
    return 1;
}

typedef struct { u8 p[3]; u8 len; u8 r, g, b, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p1; s16 x3, y3; u8 u3, v3; u16 p2; } Ft_hBF68;
extern s32 func_801EBE98_hBF68() asm("func_801EBE98");
extern s32 D_801F4478_hBF68 asm("D_801F4478");
extern Ft_hBF68 *D_1F800014_hBF68 asm("D_1F800014");
extern u16 GetTPage_hBF68(s32, s32, s32, s32) asm("GetTPage");
extern void AddPrim_hBF68(void *, void *) asm("AddPrim");
void func_801EBF68(s32 x, s32 y, void *ot) {
    Ft_hBF68 *p[4];
    Ft_hBF68 *t;
    s32 i;

    if (func_801EBE98_hBF68() == 0) {
        for (i = 0; i < D_801F4478_hBF68; i++) {
            p[i] = t = D_1F800014_hBF68;
            D_1F800014_hBF68 = t + 1;
            p[i]->x0 = x + i * 64;
            p[i]->y0 = y;
            p[i]->x1 = x + i * 64 + 64;
            p[i]->y1 = y;
            p[i]->x2 = x + i * 64;
            p[i]->y2 = y + 0x40;
            p[i]->x3 = x + i * 64 + 64;
            p[i]->y3 = y + 0x40;
            p[i]->u0 = 0;
            p[i]->v0 = i * 64;
            p[i]->u1 = 0x40;
            p[i]->v1 = i * 64;
            p[i]->u2 = 0;
            p[i]->v2 = i * 64 + 0x40;
            p[i]->u3 = 0x40;
            p[i]->v3 = i * 64 + 0x40;
            p[i]->tpage = GetTPage_hBF68(1, 0, 0x2C0, 0);
            p[i]->clut = (i + 0x1C1) << 6;
            p[i]->r = 0x80;
            p[i]->g = 0x80;
            p[i]->b = 0x80;
            p[i]->len = 9;
            p[i]->code = 0x2C;
            AddPrim_hBF68(ot, p[i]);
        }
    }
}

extern u16 D_8007E9EE_hC158 asm("D_8007E9EE");
extern void func_801D9220_hC158(s32) asm("func_801D9220");
extern s32 D_801F3C68_hC158 asm("D_801F3C68");
extern s32 D_801F3C7C_hC158 asm("D_801F3C7C");
extern s32 D_801F3C88_hC158 asm("D_801F3C88");
void func_801EC158(void) {
    if (D_8007E9EE_hC158 & 0x8000) {
        func_801D9220_hC158(1);
        D_801F3C68_hC158--;
        if (D_801F3C68_hC158 < 0) {
            D_801F3C68_hC158 = 0xE;
        }
        D_801F3C7C_hC158 = 0;
        D_801F3C88_hC158 = 1;
    }
    if (D_8007E9EE_hC158 & 0x2000) {
        func_801D9220_hC158(1);
        D_801F3C68_hC158++;
        if (D_801F3C68_hC158 >= 0xF) {
            D_801F3C68_hC158 = 0;
        }
        D_801F3C7C_hC158 = 0;
        D_801F3C88_hC158 = 1;
    }
    if (D_8007E9EE_hC158 & 0x4000) {
        func_801D9220_hC158(1);
        if (D_801F3C68_hC158 < 7) {
            D_801F3C68_hC158 += 8;
        } else if (D_801F3C68_hC158 >= 8) {
            D_801F3C68_hC158 -= 8;
        }
        D_801F3C7C_hC158 = 0;
        D_801F3C88_hC158 = 1;
    }
    if (D_8007E9EE_hC158 & 0x1000) {
        func_801D9220_hC158(1);
        if (D_801F3C68_hC158 < 7) {
            D_801F3C68_hC158 += 8;
        } else if (D_801F3C68_hC158 >= 8) {
            D_801F3C68_hC158 -= 8;
        }
        D_801F3C7C_hC158 = 0;
        D_801F3C88_hC158 = 1;
    }
}

INCLUDE_ASM("asm/ov_menu/nonmatchings/menu_801EAABC", func_801EC2D0);

extern s32 D_801F44C0_b37 asm("D_801F44C0");
extern s32 D_801F44C4_b37 asm("D_801F44C4");
extern s32 D_801F44C8_b37 asm("D_801F44C8");

void func_801EE910(s32 arg0) {
    D_801F44C0_b37 = arg0;
    D_801F44C4_b37 = arg0 + 4;
    D_801F44C8_b37 = 0;
}

extern s32 *D_801F44C0_b38 asm("D_801F44C0");
extern s32 D_801F44C8_b38 asm("D_801F44C8");

void func_801EE930(void) {
    *D_801F44C0_b38 = D_801F44C8_b38;
    D_801F44C8_b38 = 0;
}

extern u8 *D_801F44C4_hE950 asm("D_801F44C4");
extern u32 D_801F44C8_hE950 asm("D_801F44C8");
extern u8 D_801F3D20_hE950[] asm("D_801F3D20");
extern u8 D_801F3D28_hE950[] asm("D_801F3D28");
s32 func_801EE950(s32 a) {
    s32 r = 0;
    s32 sh = 0;
    s32 n = a;
    s32 b, k, v, m;

    while (n > 0) {
        b = D_801F44C8_hE950 & 7;
        v = (D_801F44C4_hE950[D_801F44C8_hE950 >> 3] >> b) & D_801F3D20_hE950[b];
        k = 8 - b;
        n -= k;
        m = v;
        if (n < 0) {
            k += n;
            m = D_801F3D28_hE950[k];
            m &= v;
        }
        r |= m << sh;
        D_801F44C8_hE950 += k;
        sh += k;
    }
    return r;
}

extern u8 *D_801F44C4_hmE9EC asm("D_801F44C4"); extern u32 D_801F44C8_hmE9EC asm("D_801F44C8"); extern u8 D_801F3D28_hmE9EC[] asm("D_801F3D28");
void func_801EE9EC(s32 v, s32 n) { while (n > 0) { u8 *p = D_801F44C4_hmE9EC; u32 pos = D_801F44C8_hmE9EC; s32 sh = pos & 7; u8 *m = &D_801F3D28_hmE9EC[sh]; s32 k = 8 - sh; p += pos >> 3; n -= k; *p = (*p & *m) | (v << sh); if (n < 0) k += n; v >>= k; D_801F44C8_hmE9EC += k; } }

/* twin of func_800DC308 */
extern s32 D_801F44D0;
void func_801EEA68(void) {
    D_801F44D0 = 1;
}

/* twin of func_800DC308 */
extern s32 D_801F44D4;
void func_801EEA78(void) {
    D_801F44D4 = 1;
}

/* twin of func_800DC308 */
extern s32 D_801F44DC;
void func_801EEA88(void) {
    D_801F44DC = 1;
}

/* twin of func_800DC308 */
extern s32 D_801F44D8;
void func_801EEA98(void) {
    D_801F44D8 = 1;
}

extern s32 D_801F44D0_hmEAA8[] asm("D_801F44D0");
s32 func_801EEAA8(void) { s32 i; for (i = 0; i < 4; i++) { if (D_801F44D0_hmEAA8[i] == 1) { D_801F44D0_hmEAA8[i] = 0; return i; } } return -1; }

extern s32 D_801F3D30_hmEAE8 asm("D_801F3D30"); extern s32 D_801F44D0_hmEAE8[] asm("D_801F44D0"); s32 UnDeliverEvent_hmEAE8(u32, s32) asm("UnDeliverEvent");
void func_801EEAE8(void) { s32 i; D_801F3D30_hmEAE8 = 0; for (i = 3; i >= 0; i--) D_801F44D0_hmEAE8[i] = 0; UnDeliverEvent_hmEAE8(0xF4000001, 4); UnDeliverEvent_hmEAE8(0xF4000001, 0x8000); UnDeliverEvent_hmEAE8(0xF4000001, 0x100); UnDeliverEvent_hmEAE8(0xF4000001, 0x2000); }

extern s32 D_801F4B80_hmEB68 asm("D_801F4B80"); extern s32 D_801F4B84_hmEB68 asm("D_801F4B84"); extern s32 D_801F4B88_hmEB68 asm("D_801F4B88"); extern s32 D_801F4B8C_hmEB68 asm("D_801F4B8C"); s32 TestEvent_hmEB68(s32) asm("TestEvent");
s32 func_801EEB68(void) { while (1) { if (TestEvent_hmEB68(D_801F4B80_hmEB68) == 1) return 0; if (TestEvent_hmEB68(D_801F4B84_hmEB68) == 1) return 1; if (TestEvent_hmEB68(D_801F4B88_hmEB68) == 1) return 2; if (TestEvent_hmEB68(D_801F4B8C_hmEB68) == 1) return 3; } }
