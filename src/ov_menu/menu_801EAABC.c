#include "menu.h"

/* The screen for saving and loading. */

/* Set the memory card screen's message lines for state id. */
void cardSetMessages(s32 page) {
    s32 base = 0x20;
    DrawBuffer *d;

    func_800DC8C8();
    switch (page) {
    case PAGE_START:
        func_800DC8E8("\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xC9\x83\x66\x81\x5B\x83\x5E\x82\xF0", 0x64); /* メモリーカードにデータを */
        func_800DC8E8("\x83\x5A\x81\x5B\x83\x75\x82\xB5\x82\xDC\x82\xB7\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x65); /* セーブします */
        func_800DC8E8("\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xA9\x82\xE7\x83\x66\x81\x5B\x83\x5E", 0x66); /* メモリーカードからデータ */
        func_800DC8E8("\x82\xF0\x83\x8D\x81\x5B\x83\x68\x82\xB5\x82\xDC\x82\xB7\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x67); /* をロードします */
        func_800DC8E8("\x83\x66\x81\x5B\x83\x5E\x82\xF0\x95\xCA\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B", 0x68); /* データを別のメモリーカー */
        func_800DC8E8("\x83\x68\x82\xC9\x83\x52\x83\x73\x81\x5B\x82\xB5\x82\xDC\x82\xB7\x81\x40\x81\x40\x81\x40\x81\x40", 0x69); /* ドにコピーします */
        func_800DC8E8("\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xA9\x82\xE7\x83\x66\x81\x5B\x83\x5E", 0x6A); /* メモリーカードからデータ */
        func_800DC8E8("\x82\xF0\x8F\xC1\x8B\x8E\x82\xB5\x82\xDC\x82\xB7\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x6B); /* を消去します */
        /* fall through */
    case PAGE_SLOT:
        func_800DC8E8("\x8E\x67\x97\x70\x82\xB7\x82\xE9\x8D\xB7\x8D\x9E\x8C\xFB\x82\xF0\x91\x49\x91\xF0\x82\xB5\x82\xC4", base + 0x20); /* 使用する差込口を選択して */
        func_800DC8E8("\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x21); /* ください */
        func_800DC8E8("\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x81\x40", base + 0x22); /* メモリーカード差込口１ */
        func_800DC8E8("\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x81\x40", base + 0x23); /* メモリーカード差込口２ */
        break;
    case PAGE_CHECK:
        func_800DC8E8("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xF0", base + 0x20); /* 差込口１のメモリーカードを */
        func_800DC8E8("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xF0", base + 0x21); /* 差込口２のメモリーカードを */
        func_800DC8E8("\x83\x60\x83\x46\x83\x62\x83\x4E\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7", base + 0x22); /* チェックしています */
        func_800DC8E8("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x81\x41\x82\x51\x8B\xA4\x82\xC9\x83\x81\x83\x82\x83\x8A\x81\x5B", base + 0x23); /* 差込口１、２共にメモリー */
        func_800DC8E8("\x83\x4A\x81\x5B\x83\x68\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x24); /* カード、 */
        func_800DC8E8("\x83\x52\x83\x93\x83\x67\x83\x8D\x81\x5B\x83\x89\x82\xCC\x94\xB2\x82\xAB\x8D\xB7\x82\xB5\x8B\x79", base + 0x25); /* コントローラの抜き差し及 */
        func_800DC8E8("\x82\xD1\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x26); /* び、 */
        func_800DC8E8("\x83\x66\x83\x42\x83\x58\x83\x4E\x83\x4A\x83\x6F\x81\x5B\x82\xF0\x8A\x4A\x82\xAF\x82\xC8\x82\xA2", base + 0x27); /* ディスクカバーを開けない */
        func_800DC8E8("\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x28); /* でください */
        break;
    case PAGE_SAVE:
        func_800DC8E8("\x83\x74\x83\x40\x83\x43\x83\x8B\x82\xF0\x91\x49\x91\xF0\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3", base + 0x20); /* ファイルを選択してくださ */
        func_800DC8E8("\x82\xA2\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x21); /* い */
        func_800DC8E8("\x91\xBC\x82\xCC\x83\x51\x81\x5B\x83\x80\x82\xCC\x83\x66\x81\x5B\x83\x5E\x82\xC5\x82\xB7\x81\x40", base + 0x22); /* 他のゲームのデータです */
        func_800DC8E8("\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x23); /*  */
        func_800DC8E8("\x82\x85\x82\x8D\x82\x90\x82\x94\x82\x99\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x24); /* ｅｍｐｔｙ */
        break;
    case PAGE_SAVING:
        func_800DC8E8("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xC9", base + 0x20); /* 差込口１のメモリーカードに */
        func_800DC8E8("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xC9", base + 0x21); /* 差込口２のメモリーカードに */
        func_800DC8E8("\x83\x5A\x81\x5B\x83\x75\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81\x42", base + 0x22); /* セーブしています。 */
        func_800DC8E8("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x81\x41\x82\x51\x8B\xA4\x82\xC9\x83\x81\x83\x82\x83\x8A\x81\x5B", base + 0x23); /* 差込口１、２共にメモリー */
        func_800DC8E8("\x83\x4A\x81\x5B\x83\x68\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x24); /* カード、 */
        func_800DC8E8("\x83\x52\x83\x93\x83\x67\x83\x8D\x81\x5B\x83\x89\x82\xCC\x94\xB2\x82\xAB\x8D\xB7\x82\xB5\x8B\x79", base + 0x25); /* コントローラの抜き差し及 */
        func_800DC8E8("\x82\xD1\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x26); /* び、 */
        func_800DC8E8("\x83\x66\x83\x42\x83\x58\x83\x4E\x83\x4A\x83\x6F\x81\x5B\x82\xF0\x8A\x4A\x82\xAF\x82\xC8\x82\xA2", base + 0x27); /* ディスクカバーを開けない */
        func_800DC8E8("\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x28); /* でください */
        break;
    case PAGE_OVERWRITE:
        func_800DC8E8("\x88\xC8\x91\x4F\x82\xCC\x83\x74\x83\x40\x83\x43\x83\x8B\x93\xE0\x97\x65\x82\xCD\x8F\xC1\x82\xA6\x82\xC4", base + 0x20); /* 以前のファイル内容は消えて */
        func_800DC8E8("\x82\xB5\x82\xDC\x82\xA2\x82\xDC\x82\xB7\x82\xAA\x81\x41\x82\xE6\x82\xEB\x82\xB5\x82\xA2\x82\xC5\x82\xB7\x82\xA9\x81\x48", base + 0x21); /* しまいますが、よろしいですか？ */
        break;
    case PAGE_LOAD:
        func_800DC8E8("\x83\x74\x83\x40\x83\x43\x83\x8B\x82\xF0\x91\x49\x91\xF0\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3", base + 0x20); /* ファイルを選択してくださ */
        func_800DC8E8("\x82\xA2\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x21); /* い */
        func_800DC8E8("\x91\xBC\x82\xCC\x83\x51\x81\x5B\x83\x80\x82\xCC\x83\x66\x81\x5B\x83\x5E\x82\xC5\x82\xB7\x81\x40", base + 0x22); /* 他のゲームのデータです */
        func_800DC8E8("\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x23); /*  */
        func_800DC8E8("\x83\x66\x81\x5B\x83\x5E\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x81\x42\x81\x40\x81\x40", base + 0x24); /* データがありません。 */
        func_800DC8E8("\x82\xB1\x82\xCC\x83\x66\x81\x5B\x83\x5E\x82\xCD\x81\x41\x8A\xF9\x82\xC9\x8B\xAD\x82\xAD\x82\xC4", base + 0x28); /* このデータは、既に強くて */
        func_800DC8E8("\x83\x52\x83\x93\x83\x65\x83\x42\x83\x6A\x83\x85\x81\x5B\x82\xB3\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81\x42", base + 0x29); /* コンティニューされています。 */
        func_800DC8E8("\x82\xB1\x82\xCC\x83\x66\x81\x5B\x83\x5E\x82\xCD\x81\x41\x83\x52\x83\x93\x83\x76\x83\x8A\x81\x5B", base + 0x2A); /* このデータは、コンプリー */
        func_800DC8E8("\x83\x67\x82\xB3\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81\x42", base + 0x2B); /* トされています。 */
        break;
    case PAGE_LOADING:
        func_800DC8E8("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xA9", base + 0x20); /* 差込口１のメモリーカードか */
        func_800DC8E8("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xA9", base + 0x21); /* 差込口２のメモリーカードか */
        func_800DC8E8("\x82\xE7\x83\x8D\x81\x5B\x83\x68\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7", base + 0x22); /* らロードしています */
        func_800DC8E8("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x81\x41\x82\x51\x8B\xA4\x82\xC9\x83\x81\x83\x82\x83\x8A\x81\x5B", base + 0x23); /* 差込口１、２共にメモリー */
        func_800DC8E8("\x83\x4A\x81\x5B\x83\x68\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x24); /* カード、 */
        func_800DC8E8("\x83\x52\x83\x93\x83\x67\x83\x8D\x81\x5B\x83\x89\x82\xCC\x94\xB2\x82\xAB\x8D\xB7\x82\xB5\x8B\x79", base + 0x25); /* コントローラの抜き差し及 */
        func_800DC8E8("\x82\xD1\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x26); /* び、 */
        func_800DC8E8("\x83\x66\x83\x42\x83\x58\x83\x4E\x83\x4A\x83\x6F\x81\x5B\x82\xF0\x8A\x4A\x82\xAF\x82\xC8\x82\xA2", base + 0x27); /* ディスクカバーを開けない */
        func_800DC8E8("\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x28); /* でください */
        break;
    case PAGE_FORMAT:
        func_800DC8E8("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCD", base + 0x20); /* 差込口１のメモリーカードは */
        func_800DC8E8("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCD", base + 0x21); /* 差込口２のメモリーカードは */
        func_800DC8E8("\x83\x74\x83\x48\x81\x5B\x83\x7D\x83\x62\x83\x67\x82\xB3\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB9\x82\xF1\x81\x42", base + 0x22); /* フォーマットされていません。 */
        func_800DC8E8("\x83\x74\x83\x48\x81\x5B\x83\x7D\x83\x62\x83\x67\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48", base + 0x23); /* フォーマットしますか？ */
        break;
    case PAGE_FORMATTING:
        func_800DC8E8("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xF0", base + 0x20); /* 差込口１のメモリーカードを */
        func_800DC8E8("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xF0", base + 0x21); /* 差込口２のメモリーカードを */
        func_800DC8E8("\x83\x74\x83\x48\x81\x5B\x83\x7D\x83\x62\x83\x67\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7", base + 0x22); /* フォーマットしています */
        func_800DC8E8("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x81\x41\x82\x51\x8B\xA4\x82\xC9\x83\x81\x83\x82\x83\x8A\x81\x5B", base + 0x23); /* 差込口１、２共にメモリー */
        func_800DC8E8("\x83\x4A\x81\x5B\x83\x68\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x24); /* カード、 */
        func_800DC8E8("\x83\x52\x83\x93\x83\x67\x83\x8D\x81\x5B\x83\x89\x82\xCC\x94\xB2\x82\xAB\x8D\xB7\x82\xB5\x8B\x79", base + 0x25); /* コントローラの抜き差し及 */
        func_800DC8E8("\x82\xD1\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x26); /* び、 */
        func_800DC8E8("\x83\x66\x83\x42\x83\x58\x83\x4E\x83\x4A\x83\x6F\x81\x5B\x82\xF0\x8A\x4A\x82\xAF\x82\xC8\x82\xA2", base + 0x27); /* ディスクカバーを開けない */
        func_800DC8E8("\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x28); /* でください */
        func_800DC8E8("", base + 0x29); /*  */
        break;
    case PAGE_NO_CARD:
        func_800DC8E8("\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xC9", base + 0x20); /* メモリーカード差込口１に */
        func_800DC8E8("\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xC9", base + 0x21); /* メモリーカード差込口２に */
        func_800DC8E8("\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xAA", base + 0x22); /* メモリーカードが */
        func_800DC8E8("\x82\xB3\x82\xB3\x82\xC1\x82\xC4\x82\xA2\x82\xDC\x82\xB9\x82\xF1\x81\x42", base + 0x23); /* ささっていません。 */
        D_801F3C78 = 0;
        break;
    case PAGE_SAVE_FAILED:
        func_800DC8E8("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x20); /* 差込口１のメモリーカードの */
        func_800DC8E8("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x21); /* 差込口２のメモリーカードの */
        func_800DC8E8("\x83\x5A\x81\x5B\x83\x75\x82\xC9\x8E\xB8\x94\x73\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81\x42", base + 0x22); /* セーブに失敗しました。 */
        func_800DC8E8("\x8D\xC4\x93\x78\x82\xE2\x82\xE8\x82\xC8\x82\xA8\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x42", base + 0x23); /* 再度やりなおしてください。 */
        D_801F3C78 = 0;
        break;
    case PAGE_LOAD_FAILED:
        func_800DC8E8("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x20); /* 差込口１のメモリーカードの */
        func_800DC8E8("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x21); /* 差込口２のメモリーカードの */
        func_800DC8E8("\x83\x8D\x81\x5B\x83\x68\x82\xC9\x8E\xB8\x94\x73\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81\x42", base + 0x22); /* ロードに失敗しました。 */
        func_800DC8E8("\x8D\xC4\x93\x78\x82\xE2\x82\xE8\x82\xC8\x82\xA8\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x42", base + 0x23); /* 再度やりなおしてください。 */
        D_801F3C78 = 0;
        break;
    case PAGE_DAMAGED:
        func_800DC8E8("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x20); /* 差込口１のメモリーカードの */
        func_800DC8E8("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x21); /* 差込口２のメモリーカードの */
        func_800DC8E8("\x83\x5A\x81\x5B\x83\x75\x83\x66\x81\x5B\x83\x5E\x82\xAA\x89\xF3\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81\x42", base + 0x22); /* セーブデータが壊れています。 */
        D_801F3C78 = 0;
        break;
    case PAGE_NO_DATA:
        func_800DC8E8("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xC9", base + 0x20); /* 差込口１のメモリーカードに */
        func_800DC8E8("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xC9", base + 0x21); /* 差込口２のメモリーカードに */
        func_800DC8E8("\x83\x5A\x81\x5B\x83\x75\x83\x66\x81\x5B\x83\x5E\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB9\x82\xF1", base + 0x23); /* セーブデータがありません */
        D_801F3C78 = 0;
        break;
    case PAGE_FORMAT_FAILED:
        func_800DC8E8("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x20); /* 差込口１のメモリーカードの */
        func_800DC8E8("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x21); /* 差込口２のメモリーカードの */
        func_800DC8E8("\x83\x74\x83\x48\x81\x5B\x83\x7D\x83\x62\x83\x67\x82\xC9\x8E\xB8\x94\x73\x82\xB5\x82\xDC\x82\xB5\x82\xBD", base + 0x22); /* フォーマットに失敗しました */
        D_801F3C78 = 0;
        break;
    case PAGE_FULL:
        func_800DC8E8("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x20); /* 差込口１のメモリーカードの */
        func_800DC8E8("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x21); /* 差込口２のメモリーカードの */
        func_800DC8E8("\x8B\xF3\x82\xAB\x83\x75\x83\x8D\x83\x62\x83\x4E\x82\xAA\x95\x73\x91\xAB\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7", base + 0x22); /* 空きブロックが不足しています */
        D_801F3C78 = 0;
        break;
    }
    D_8007EE88->draw.clip.x = 0;
    D_8007EE88->draw.clip.y = 0;
    D_8007EE88->draw.clip.w = 0x280;
    D_8007EE88->draw.clip.h = 0x1C0;
    d = &D_8007EE88[1];
    d->draw.clip.x = 0;
    d->draw.clip.y = 0;
    d->draw.clip.w = 0x280;
    d->draw.clip.h = 0x1C0;
}

/* Draw the frame of the cursor around block n. */
void cardDrawBlockFrame(s32 bx, s32 by, s32 n, void *ot) {
    LINE_F4 *p;
    LINE_F2 *q;
    s32 x = bx + n * 34 + 8;
    s32 y = by + 0xE;

    if (n >= 8) {
        x = bx + (n - 8) * 34 + 8;
        y = by + 0x30;
    }
    p = (LINE_F4 *)D_1F800014;
    D_1F800014 = (u8 *)(p + 1);
    setLineF4(p);
    p->x0 = x - 1;
    p->y0 = y - 1;
    p->x1 = x + 0x20;
    p->y1 = y - 1;
    p->x2 = x + 0x20;
    p->y2 = y + 0x20;
    p->x3 = x - 1;
    p->y3 = y + 0x20;
    setRGB0(p, 0xFF, 0xFF, 0xFF);
    AddPrim(ot, p);
    q = (LINE_F2 *)D_1F800014;
    D_1F800014 = (u8 *)(q + 1);
    setLineF2(q);
    q->x0 = x - 1;
    q->y0 = y + 0x20;
    q->x1 = x - 1;
    q->y1 = y - 1;
    setRGB0(q, 0xFF, 0xFF, 0xFF);
    AddPrim(ot, q);
}

/* Does this block hold a saved game of ours? */
s32 cardBlockIsOurs(s32 block) {
    return strstr(D_801F46D0[D_801F4B98[block][D_801F3CB0]][D_801F3CB0].name, "USCHRO") != 0;
}

/* First save slot number (0-14) not used by a file on the card, or -1. */
s32 cardFreeNumber(void) {
    s32 use[0xF];
    s32 i;

    for (i = 0xE; i >= 0; i--) {
        use[i] = 0;
    }
    for (i = 0; i < D_801F46C8[D_801F3CB0]; i++) {
        if (cardBlockIsOurs(i) != 0) {
            use[strtoul(&D_801F46D0[D_801F4B98[i][D_801F3CB0]][D_801F3CB0].name[18], &D_801F4100.end, 0)] = 1;
        }
    }
    for (i = 0; i < 0xF; i++) {
        if (use[i] == 0) {
            return i;
        }
    }
    return -1;
}

/* Draw the icons of the 15 blocks; the chosen one is bright. */
void cardDrawBlocks(s32 x, s32 y, s32 sel, void *ot) {
    s32 i, c, dy, col;

    for (i = 0; i < D_801F46C8[D_801F3CB0]; i++) {
        c = i;
        dy = 0;
        col = 0x404040;
        if (i >= 8) {
            c = i - 8;
            dy = 0x22;
        }
        if (i == sel) {
            col = 0x808080;
        }
        if (cardBlockIsOurs(i) == 0) {
            s32 e = dy + 0xE;

            cardDrawFileIcon(x + c * 34 + 8, y + e, 0, ot, col);
        } else {
            s32 e = dy + 0xE;

            cardDrawFileIcon(x + c * 34 + 8, y + e, strtoul(D_801F46D0[D_801F4B98[i][D_801F3CB0]][D_801F3CB0].name + 18, &D_801F4100.end, 0) + 1, ot, col);
        }
    }
    cardDrawBlockFrame(x, y, sel, ot);
}

/* Draw the progress bar. It only counts frames. */
void cardDrawProgress(s32 x, s32 y, void *ot) {
    POLY_G4 *p[2];
    POLY_G4 *q;
    s32 i;

    menuDrawPart(x, y, D_801F4000[0], 0x51, ot, 0, 0x808080);
    for (i = 0; i < 2; i++) {
        do { /* FAKE: only steers register allocation */
            q = (POLY_G4 *)D_1F800014;
        } while (0);
        p[i] = q;
        D_1F800014 = (u8 *)(q + 1);
        setlen(p[i], 8);
        do { /* FAKE: only steers register allocation */
            p[i]->code = 0x38;
        } while (0);
        p[i]->x0 = x + 8;
        p[i]->y0 = y + i * 4 + 0xE;
        p[i]->x1 = x + (((u32)(D_801F4688 * 5) >> 2) + 8);
        p[i]->y1 = y + i * 4 + 0xE;
        p[i]->x2 = x + 8;
        p[i]->y2 = y + i * 4 + 0x12;
        p[i]->x3 = x + (((u32)(D_801F4688 * 5) >> 2) + 8);
        p[i]->y3 = y + i * 4 + 0x12;
        if (i != 0) {
            p[i]->r2 = 0xFF;
            p[i]->g2 = 0x6C;
            p[i]->b2 = 0x6C;
            p[i]->r3 = 0xFF;
            p[i]->g3 = 0x6C;
            p[i]->b3 = 0x6C;
            p[i]->r0 = 0xFF;
            p[i]->g0 = 0xE4;
            p[i]->b0 = 0xE4;
            p[i]->r1 = 0xFF;
            p[i]->g1 = 0xE4;
            p[i]->b1 = 0xE4;
        } else {
            p[0]->r0 = 0xFF;
            p[0]->g0 = 0x6C;
            p[0]->b0 = 0x6C;
            p[0]->r1 = 0xFF;
            p[0]->g1 = 0x6C;
            p[0]->b1 = 0x6C;
            p[0]->r2 = 0xFF;
            p[0]->g2 = 0xE4;
            p[0]->b2 = 0xE4;
            p[0]->r3 = 0xFF;
            p[0]->g3 = 0xE4;
            p[0]->b3 = 0xE4;
        }
        AddPrim(ot, p[i]);
    }
}

/* Draw the summary of a saved game. */
void cardDrawSummary(s32 x, s32 y, s32 block, void *ot) {
    u8 buf[16];
    u8 nm[16];
    u8 b1[8], b2[8], b3[8];
    s32 i, j, a, b, sec, min, hr;
    u32 tm, mon;
    s32 lo, mid, hi;

    nm[12] = 0;
    nm[13] = 0;
    bitsBegin(D_801F44E4[D_801F4B98[block][D_801F3CB0]].info);
    for (i = 0; i < 12; i++) {
        nm[i] = bitsRead(8);
    }
    for (i = 0; i < 3; i++) {
        D_801F44B0[i] = bitsRead(8);
    }
    tm = bitsRead(0x20);
    mon = bitsRead(0x20);
    a = bitsRead(8);
    b = bitsRead(0x10);
    D_801F44BC = bitsRead(2);
    bitsEnd(D_801F44E4[D_801F4B98[block][D_801F3CB0]].info);
    if (D_801F44BC != 0 && D_801F31A4 == 2) {
        return;
    }
    if (func_800DC930() != 0) {
        switch (D_801F3C7C) {
        case 0:
            D_801F3C7C = 1;
            break;
        case 1:
            D_801F3C7C = 2;
            break;
        }
    }
    cardDrawPortraits(x + 4, y + 0xC, D_8007EE0C + 4);
    func_80029684(buf, "%2d", a & 0xFF);
    if (D_801F44BC & 1) {
        menuDrawPart(x + 0x130, y + 0x14, D_801F4000[0], 6, ot, 0, 0x108080);
        menuDrawDigits(x + 0x13E, y + 0x15, buf, ot, 0x108080);
    } else {
        menuDrawPart(x + 0x130, y + 0x14, D_801F4000[0], 6, ot, 0, 0x808080);
        menuDrawDigits(x + 0x13E, y + 0x15, buf, ot, 0x808080);
    }
    sec = tm / 60;
    min = sec / 60;
    sec = sec % 60;
    hr = min / 60;
    min = min % 60;
    menuDrawPart(x + 0x161, y + 0xE, D_801F4000[0], 0x24, ot, 0, 0x808080);
    func_80029684(buf, "%03d:%02d:%02d", hr, min, sec);
    menuDrawSmallDigitsWhite(x + 0x181, y + 0xE, buf, ot);
    func_80029684(buf, "%9d", mon);
    lo = mon % 1000;
    mid = mon / 1000 % 1000;
    hi = mon / 1000 / 1000 % 1000;
    memcpy(buf, "           ", 12);
    if (mid == 0 && hi == 0) {
        func_80029684(b1, "%3d", lo);
    } else {
        func_80029684(b1, "%03d", lo);
    }
    if (hi == 0) {
        func_80029684(b2, "%3d", mid);
    } else {
        func_80029684(b2, "%03d", mid);
    }
    func_80029684(b3, "%3d", hi);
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
    menuDrawSmallDigitsWhite(x + 0x168, y + 0x1C, buf, ot);
    menuDrawPart(x + 0x1C0, y + 0x1C, D_801F4000[0], 0x21, ot, 0, 0x808080);
    if (D_801F3C7C >= 2) {
        j = 0;
        do {
        } while (*(u8 *)(D_801F4050[j++] + (s32)D_801F4050) <= b);
        j -= 2;
        menuDrawText((u8 *)(D_801F4050[j] + (s32)D_801F4050 + 1), x + 0xC8, y + 0x26, 0x808080);
        menuDrawName(nm, x + 0xC8, y + 0x10, 0x808080);
    }
}

/* Load the three portraits, once those of the last file are out of the way. */
void cardLoadPortraits(s32 a, s32 b, s32 c) {
    if (D_801F3C88 != 0) {
        if (func_80044DD4() != 0) {
            if (D_801F4474 == 0) {
                func_800458F4();
                D_801F4474 = 1;
            }
        } else {
            D_801F3C84 = 0;
            D_801F3C88 = 0;
            D_801F4474 = 0;
            func_8004582C(5);
            if (a != 0xFF) {
                D_801F4490[0].file = a + 0x736;
                D_801F4490[0].dst = D_801F4480[0];
                D_801F3C84++;
            }
            if (b != 0xFF) {
                D_801F4490[1].file = b + 0x736;
                D_801F4490[1].dst = D_801F4480[1];
                D_801F3C84++;
            }
            if (c != 0xFF) {
                D_801F4490[2].file = c + 0x736;
                D_801F4490[2].dst = D_801F4480[2];
                D_801F3C84++;
            }
            D_801F4478 = D_801F3C84;
            D_801F4490[D_801F3C84].dst = 0;
            func_80046698(D_801F4490, 0);
        }
    }
}

/* Upload one waiting page per call; 0 once none are left. */
s32 cardUploadPortraits(void) {
    cardLoadPortraits(D_801F44B0[0], D_801F44B0[1], D_801F44B0[2]);
    if (D_801F3C84 == 0) {
        return 0;
    }
    if (D_801F4474 == 0 && func_80044DD4() == 0 && D_801F3C7C >= 2) {
        func_800DC7EC(D_801F4480[D_801F3C84 - 1], 0, D_801F3C84 + 0x1C0, 0x2C0, (D_801F3C84 - 1) << 6);
        D_801F3C84--;
    }
    return 1;
}

/* Draw the portraits. */
void cardDrawPortraits(s32 x, s32 y, void *ot) {
    POLY_FT4 *p[4];
    POLY_FT4 *t;
    s32 i;

    if (cardUploadPortraits() == 0) {
        for (i = 0; i < D_801F4478; i++) {
            p[i] = t = (POLY_FT4 *)D_1F800014;
            D_1F800014 = (u8 *)(t + 1);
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
            p[i]->tpage = GetTPage(1, 0, 0x2C0, 0);
            p[i]->clut = (i + 0x1C1) << 6;
            p[i]->r0 = 0x80;
            p[i]->g0 = 0x80;
            p[i]->b0 = 0x80;
            setlen(p[i], 9);
            p[i]->code = 0x2C;
            AddPrim(ot, p[i]);
        }
    }
}

/* Move the cursor over the blocks, two rows of 8 and 7. */
void cardMoveCursor(void) {
    if (D_8007E9EE & PAD_LEFT) {
        menuPlaySound(1);
        D_801F3C68--;
        if (D_801F3C68 < 0) {
            D_801F3C68 = 0xE;
        }
        D_801F3C7C = 0;
        D_801F3C88 = 1;
    }
    if (D_8007E9EE & PAD_RIGHT) {
        menuPlaySound(1);
        D_801F3C68++;
        if (D_801F3C68 >= 0xF) {
            D_801F3C68 = 0;
        }
        D_801F3C7C = 0;
        D_801F3C88 = 1;
    }
    if (D_8007E9EE & PAD_DOWN) {
        menuPlaySound(1);
        if (D_801F3C68 < 7) {
            D_801F3C68 += 8;
        } else if (D_801F3C68 >= 8) {
            D_801F3C68 -= 8;
        }
        D_801F3C7C = 0;
        D_801F3C88 = 1;
    }
    if (D_8007E9EE & PAD_UP) {
        menuPlaySound(1);
        if (D_801F3C68 < 7) {
            D_801F3C68 += 8;
        } else if (D_801F3C68 >= 8) {
            D_801F3C68 -= 8;
        }
        D_801F3C7C = 0;
        D_801F3C88 = 1;
    }
}

/* Memory card save/load page: one page at a time, then drawing, then polling the card. */
s32 cardPage(s32 buffer) {
    s32 px[2] = { 0x2A, 0xFD };
    s32 py[6] = { 0x2A, 0xC4, 0xF4, 0x124, 0x13C, 0x154 };
    s32 unused[2]; /* FAKE: unused stack slot */
    char buf[16];
    char buf2[16];
    char buf3[16];
    s32 e0[2], e1[2], e2[2], e3[2], e4[2], e5[2], e6[2], e7[2], e8[2], e9[2], e10[2];
    s32 x0, y0, x1, y1, x2, y2, x3, y3;
    s32 i, j, k, n, f, g;
    Menu *m = &D_801F4100;

    D_801F4470 = 0;
    y1 = 0x140;
    x0 = 0x58;
    x1 = 0x8A;
    y0 = 0x10A;
    x2 = 0x42;
    y2 = 0x54;
    x3 = 0x54;
    y3 = 0xE6;
    if (func_800DC930() == 0) {
        m->delay = 4;
    }
    m->frames++;
    if (m->frames >= 3) {
        SetDispMask(1);
    }
    switch (m->page) {
    case PAGE_START:
        if (PAD.repeat & PAD_UP) {
            menuPlaySound(1);
            D_801F4100.item--;
        }
        if (PAD.repeat & PAD_DOWN) {
            menuPlaySound(1);
            D_801F4100.item++;
        }
        if (pressedAlone(PAD_OK)) {
            if (D_800E21F8 == 0 || D_801F4100.item != 0) {
                if (func_800DC930() != 0) {
                    menuPlaySound(8);
                    D_801F4100.page++;
                    cardSetMessages(D_801F4100.page);
                }
            } else {
                menuPlaySound(24);
            }
        }
        if (D_801F4100.item < 0) {
            D_801F4100.item = 1;
        } else if (D_801F4100.item >= 2) {
            D_801F4100.item = 0;
        }
        menuDrawPart(x0, y0, D_801F4000[0], 0x55, D_8007EE0C + 4, 0, 0x808080);
        menuDrawText(menuMessage(D_800E6968, D_801F4100.item + 0x26), x0 + 8, y0 + 12, 0x808080);
        break;
    case PAGE_SLOT:
        if (PAD.repeat & PAD_UP) {
            menuPlaySound(1);
            D_801F3CB0--;
            D_801F4100.delay = 2;
        }
        if (PAD.repeat & PAD_DOWN) {
            menuPlaySound(1);
            D_801F3CB0++;
            D_801F4100.delay = 2;
        }
        if (pressedAlone(PAD_OK)) {
            menuPlaySound(8);
            D_801F4100.page++;
            D_801F3CBC[D_801F3CB0] = 0;
            D_801F3CC4 = 0;
            cardSetMessages(D_801F4100.page);
            D_801F3C9C = 0;
            D_801F4688 = 0;
            D_801F3C78 = 0;
        }
        if (D_801F3CB0 < 0) {
            D_801F3CB0 = 1;
        } else if (D_801F3CB0 >= 2) {
            D_801F3CB0 = 0;
        }
        {
            s32 dy; /* FAKE: keeps the constant with the row offset */

            menuDrawCursor(x1 + 0x40, y1 + (dy = D_801F3CB0 * 18 + 0x1E), 1, D_8007EE0C + 4);
        }
        if (D_801F31A4 == 0) {
            menuDrawPart(x0, y0, D_801F4000[0], 0x55, D_8007EE0C + 4, 0, 0x808080);
            menuDrawText(menuMessage(D_800E6968, D_801F4100.item + 0x26), x0 + 8, y0 + 12, 0x808080);
        }
        menuDrawPart(x1, y1, D_801F4000[0], 0x56, D_8007EE0C + 4, 0, 0x808080);
        menuDrawText(menuMessage(D_800E6968, 0x28), x1 + 8, y1 + 12, 0x808080);
        break;
    case PAGE_CHECK:
        if ((D_801F3CBC[D_801F3CB0] & 0x20) && D_801F4688 == 0xFF) {
            menuPlaySound(8);
            D_801F4100.page = (D_801F4100.item + 1) << 4;
            if (D_801F4100.page == PAGE_SAVE) {
                f = 0;
                if (D_801F46C8[D_801F3CB0] == 15) {
                    for (i = 0; i < D_801F46C8[D_801F3CB0]; i++) {
                        if (cardBlockIsOurs(i) != 0) {
                            f = 1;
                        }
                    }
                } else {
                    f = 1;
                }
                if (f == 0) {
                    D_801F4100.page = PAGE_FULL;
                }
            } else {
                for (k = 0, g = 0; k < D_801F46C8[D_801F3CB0]; k++) {
                    if (cardBlockIsOurs(k) != 0) {
                        g = 1;
                    }
                }
                if (g == 0) {
                    D_801F4100.page = PAGE_NO_DATA;
                }
            }
            cardSetMessages(D_801F4100.page);
            D_801F3C7C = 0;
            D_801F3C88 = 1;
            D_801F3C9C = 0;
            D_801F4688 = 0;
            D_801F3C78 = 0;
        } else {
            cardDrawProgress(x0 + 0x80, y0 - 0x20, D_8007EE0C + 4);
            if ((D_801F3CBC[D_801F3CB0] & 0x10) || (D_801F3CBC[D_801F3CB0] & 8)) {
                if (D_801F3CBC[D_801F3CB0] & 8) {
                    D_801F46C8[D_801F3CB0] = 15;
                }
                D_801F3C9C += (16 - D_801F46C8[D_801F3CB0]) * 1500;
                if (D_801F3C9C > 0xFF00) {
                    D_801F3C9C = 0xFF00;
                }
                D_801F4688 = D_801F3C9C >> 8;
            }
            D_801F3C78++;
            menuDrawPart(x0, y0, D_801F4000[0], 0x55, D_8007EE0C + 4, 0, 0x808080);
            menuDrawText(menuMessage(D_800E6968, D_801F3CB0 + 0x29), x0 + 8, y0 + 12, 0x808080);
            menuDrawPart(x1, y1, D_801F4000[0], 0x56, D_8007EE0C + 4, 0, 0x808080);
            menuDrawText(menuMessage(D_800E6968, 0x2B), x1 + 8, y1 + 12, 0x808080);
        }
        break;
    case PAGE_SAVE:
        menuDrawPart(x2, y2, D_801F4000[0], D_801F3CB0 + 0x52, D_8007EE0C + 4, 0, 0x808080);
        menuDrawPart(x3, y3, D_801F4000[0], 0x54, D_8007EE0C + 4, 0, 0x808080);
        if (func_800DC930() != 0) {
            {
                DrawBuffer *r0 = &D_8007EE88[0];
                DrawBuffer *r1 = &D_8007EE88[1];

                r0->draw.clip.x = 0;
                r0->draw.clip.y = 0;
                r0->draw.clip.w = 0x280;
                r0->draw.clip.h = y1 - 4;
                r1->draw.clip.x = 0;
                r1->draw.clip.y = 0;
                r1->draw.clip.w = 0x280;
                r1->draw.clip.h = y1 - 4;
            }
        } else {
            menuDrawPart(x1, y1, D_801F4000[0], 0x56, D_8007EE0C + 4, 0, 0x808080);
            menuDrawText(menuMessage(D_800E6968, 0x2C), x1 + 8, y1 + 12, 0x808080);
        }
        cardDrawBlocks(x2, y2, D_801F3C68, D_8007EE0C + 4);
        cardMoveCursor();
        if (D_801F3C68 < D_801F46C8[D_801F3CB0]) {
            if (cardBlockIsOurs(D_801F3C68) != 0) {
                cardDrawSummary(x3, y3, D_801F3C68, D_8007EE0C + 4);
                func_80029684(buf, "%2d", strtoul(&D_801F46D0[D_801F4B98[D_801F3C68][D_801F3CB0]][D_801F3CB0].name[18], &D_801F4100.end, 0) + 1);
                menuDrawSmallDigitsWhite(x3 + 0x30, y3 - 2, buf, D_8007EE0C + 4);
            } else {
                menuDrawText(menuMessage(D_800E6968, 0x2D), x3 + 8, y3 + 12, 0x808080);
            }
            if (pressedAlone(PAD_OK)) {
                if (cardBlockIsOurs(D_801F3C68) != 0) {
                    menuPlaySound(8);
                    D_801F4100.page = PAGE_OVERWRITE;
                    D_801F4100.w30[0] = 1;
                    cardSetMessages(D_801F4100.page);
                } else {
                    menuPlaySound(24);
                }
            }
        } else {
            menuDrawText(menuMessage(D_800E6968, 0x2E), x3 + 8, y3 + 12, 0x808080);
            if (pressedAlone(PAD_OK)) {
                menuPlaySound(8);
                if (D_801F3CBC[D_801F3CB0] & 8) {
                    D_801F4100.page = PAGE_FORMAT;
                    D_801F4100.w30[0] = 1;
                } else {
                    D_801F4100.page++;
                    D_801F3C6C = 1;
                }
                cardSetMessages(D_801F4100.page);
            }
        }
        break;
    case PAGE_SAVING:
        menuDrawPart(x2, y2, D_801F4000[0], D_801F3CB0 + 0x52, D_8007EE0C + 4, 0, 0x808080);
        cardDrawBlocks(x2, y2, D_801F3C68, D_8007EE0C + 4);
        menuDrawPart(x0, y0, D_801F4000[0], 0x55, D_8007EE0C + 4, 0, 0x808080);
        menuDrawText(menuMessage(D_800E6968, D_801F3CB0 + 0x2F), x0 + 8, y0 + 12, 0x808080);
        menuDrawPart(x1, y1, D_801F4000[0], 0x56, D_8007EE0C + 4, 0, 0x808080);
        menuDrawText(menuMessage(D_800E6968, 0x2B), x1 + 8, y1 + 12, 0x808080);
        i = D_801F3C68;
        n = 0;
        if (i >= 8) {
            i -= 8;
            n = 0x22;
        }
        {
            s32 dy; /* FAKE: keeps the constant with the row offset */

            cardDrawFileIcon(x2 + i * 34 + 8, y2 + (dy = n + 14), cardFreeNumber() + 1, D_8007EE0C + 4, 0x808080);
        }
        cardDrawProgress(x0 + 0x80, y0 - 0x20, D_8007EE0C + 4);
        if (D_801F3C78 >= 51) {
            D_801F3C9C += 0x400;
            if (D_801F3C9C > 0xFF00) {
                D_801F3C9C = 0xFF00;
            }
            D_801F4688 = D_801F3C9C >> 8;
        }
        D_801F3C78++;
        if (D_8006B3F4 | D_8006B456) {
            func_80029684(buf, "%4d", D_801F3C74);
            menuDrawDigitsWhite(x3, y3 - 0x20, buf, D_8007EE0C + 5);
        }
        if (D_801F3C6C == 0) {
            if (D_801F3CAC != 0) {
                cardButtonsOn();
                D_801F4100.page = PAGE_SAVE_FAILED;
                D_801F3C78 = 0;
                cardSetMessages(D_801F4100.page);
                D_801F3CAC = 0;
                saveFree();
            } else if (D_801F3CA4 == 0 && D_801F4688 >= 0xFF) {
                cardSync(0, &e0[0], &e0[1]);
                D_801F3CA4 = 0;
                D_801F4688 = 0;
                D_801F3CBC[0] = D_801F3CBC[1] = 0;
                D_801F4688 = 0;
                D_801F4100.page = D_801F3C8C;
                menuPlaySoundVolume(0x19, 0x20);
                menuPlaySoundVolume(0x76, 0x40);
                D_800E21F0 = 1;
                saveFree();
                cardButtonsOn();
                cardSetMessages(D_801F4100.page);
            }
        }
        break;
    case PAGE_OVERWRITE:
        if (PAD.repeat & PAD_UP) {
            menuPlaySound(1);
            D_801F4100.w30[0]--;
        }
        if (PAD.repeat & PAD_DOWN) {
            menuPlaySound(1);
            D_801F4100.w30[0]++;
        }
        if (pressedAlone(PAD_OK)) {
            menuPlaySound(8);
            if (D_801F4100.w30[0] == 0) {
                D_801F3C6C = 2;
                D_801F4100.page = PAGE_SAVING;
                D_801F3C78 = 0;
            } else {
                D_801F4100.page = PAGE_SAVE;
                D_801F3C7C = 0;
                D_801F3C88 = 1;
                D_801F3C9C = 0;
                D_801F4688 = 0;
                D_801F3C78 = 0;
            }
            cardSetMessages(D_801F4100.page);
        }
        if (D_801F4100.w30[0] < 0) {
            D_801F4100.w30[0] = 1;
        } else if (D_801F4100.w30[0] >= 2) {
            D_801F4100.w30[0] = 0;
        }
        menuDrawPart(x2, y2, D_801F4000[0], D_801F3CB0 + 0x52, D_8007EE0C + 4, 0, 0x808080);
        cardDrawBlocks(x2, y2, D_801F3C68, D_8007EE0C + 4);
        menuDrawPart(x3, y3, D_801F4000[0], 0x54, D_8007EE0C + 4, 0, 0x808080);
        cardDrawSummary(x3, y3, D_801F3C68, D_8007EE0C + 4);
        func_80029684(buf2, "%2d", strtoul(&D_801F46D0[D_801F4B98[D_801F3C68][D_801F3CB0]][D_801F3CB0].name[18], &D_801F4100.end, 0) + 1);
        menuDrawSmallDigitsWhite(x3 + 0x30, y3 - 2, buf2, D_8007EE0C + 4);
        {
            s32 dy; /* FAKE: keeps the constant with the row offset */

            menuDrawCursor(x1 + 0x10E, y1 + (dy = D_801F4100.w30[0] * 22 + 0x20), 1, D_8007EE0C + 4);
        }
        menuDrawPart(x1, y1, D_801F4000[0], 0x56, D_8007EE0C + 4, 0, 0x808080);
        menuDrawText(menuMessage(D_800E6968, 0x31), x1 + 8, y1 + 12, 0x808080);
        menuDrawPart(x1 + 0x108, y1 + 0x10, D_801F4000[0], 0x57, D_8007EE0C + 4, 0, 0x808080);
        menuDrawText("YES", x1 + 0x126, y1 + 0x20, 0x808080);
        menuDrawText("NO", x1 + 0x126, y1 + 0x36, 0x808080);
        break;
    case PAGE_LOAD:
        menuDrawPart(x2, y2, D_801F4000[0], D_801F3CB0 + 0x52, D_8007EE0C + 4, 0, 0x808080);
        menuDrawPart(x3, y3, D_801F4000[0], 0x54, D_8007EE0C + 4, 0, 0x808080);
        if (func_800DC930() != 0) {
            {
                DrawBuffer *r0 = &D_8007EE88[0];
                DrawBuffer *r1 = &D_8007EE88[1];

                r0->draw.clip.x = 0;
                r0->draw.clip.y = 0;
                r0->draw.clip.w = 0x280;
                r0->draw.clip.h = y1 - 4;
                r1->draw.clip.x = 0;
                r1->draw.clip.y = 0;
                r1->draw.clip.w = 0x280;
                r1->draw.clip.h = y1 - 4;
            }
        } else {
            menuDrawPart(x1, y1, D_801F4000[0], 0x56, D_8007EE0C + 4, 0, 0x808080);
            menuDrawText(menuMessage(D_800E6968, 0x2C), x1 + 8, y1 + 12, 0x808080);
        }
        cardDrawBlocks(x2, y2, D_801F3C68, D_8007EE0C + 4);
        cardMoveCursor();
        if (D_801F3C68 < D_801F46C8[D_801F3CB0]) {
            if (cardBlockIsOurs(D_801F3C68) != 0) {
                cardDrawSummary(x3, y3, D_801F3C68, D_8007EE0C + 4);
                func_80029684(buf3, "%2d", strtoul(&D_801F46D0[D_801F4B98[D_801F3C68][D_801F3CB0]][D_801F3CB0].name[18], &D_801F4100.end, 0) + 1);
                menuDrawSmallDigitsWhite(x3 + 0x30, y3 - 2, buf3, D_8007EE0C + 4);
                if ((D_801F44BC & 1) && D_801F31A4 == 2) {
                    menuDrawText(menuMessage(D_800E6968, 0x85), x3 + 8, y3 + 12, 0x808080);
                } else if ((D_801F44BC & 2) && D_801F31A4 == 2) {
                    menuDrawText(menuMessage(D_800E6968, 0x84), x3 + 8, y3 + 12, 0x808080);
                }
            } else {
                menuDrawText(menuMessage(D_800E6968, 0x2D), x3 + 8, y3 + 12, 0x808080);
            }
            if (pressedAlone(PAD_OK)) {
                if (cardBlockIsOurs(D_801F3C68) != 0 && (D_801F44BC == 0 || D_801F31A4 != 2)) {
                    menuPlaySound(8);
                    D_801F4100.page++;
                    cardSetMessages(D_801F4100.page);
                    D_801F3C70 = 1;
                    D_801F3C90 = 0;
                } else {
                    menuPlaySound(24);
                }
            }
        } else {
            if (pressedAlone(PAD_OK)) {
                menuPlaySound(24);
            }
            menuDrawText(menuMessage(D_800E6968, 0x32), x3 + 8, y3 + 12, 0x808080);
        }
        break;
    case PAGE_LOADING:
        menuDrawPart(x2, y2, D_801F4000[0], D_801F3CB0 + 0x52, D_8007EE0C + 4, 0, 0x808080);
        cardDrawBlocks(x2, y2, D_801F3C68, D_8007EE0C + 4);
        menuDrawPart(x0, y0, D_801F4000[0], 0x55, D_8007EE0C + 4, 0, 0x808080);
        menuDrawText(menuMessage(D_800E6968, D_801F3CB0 + 0x33), x0 + 8, y0 + 12, 0x808080);
        menuDrawPart(x1, y1, D_801F4000[0], 0x56, D_8007EE0C + 4, 0, 0x808080);
        menuDrawText(menuMessage(D_800E6968, 0x2B), x1 + 8, y1 + 12, 0x808080);
        cardDrawProgress(x0 + 0x80, y0 - 0x20, D_8007EE0C + 4);
        if (D_801F3C78 >= 51) {
            D_801F3C9C += 0x438;
            if (D_801F3C9C > 0xFF00) {
                D_801F3C9C = 0xFF00;
            }
            D_801F4688 = D_801F3C9C >> 8;
        }
        D_801F3C78++;
        if (D_801F4688 >= 0xFF && D_801F3C90 == 0) {
            menuPlaySoundVolume(0x19, 0x20);
            menuPlaySoundVolume(0x76, 0x40);
            D_801F3C90 = 1;
        }
        if (D_801F3C70 == 0 && D_801F3CA4 == 0 && D_801F3C94 == 1 && D_801F4688 >= 0xFF) {
            D_801F4100.page = D_801F3C8C;
            cardSetMessages(D_801F4100.page);
            D_801F319C = 1;
            D_801F3188 = 0;
            for (j = 0; j < 3; j++) {
                if (D_8006EBC8.b2DE4[j] < 0x2C) {
                    D_801F3188++;
                }
            }
        }
        if (D_801F3C70 == 0 && D_801F3CA4 == 0 && D_801F3C94 != 1) {
            if (D_801F3C94 == 0) {
                D_801F4100.page = PAGE_LOAD_FAILED;
            } else {
                D_801F4100.page = PAGE_DAMAGED;
            }
            cardSetMessages(D_801F4100.page);
        }
        break;
    case PAGE_FORMAT:
        if (PAD.repeat & PAD_UP) {
            menuPlaySound(1);
            D_801F4100.w30[0]--;
        }
        if (PAD.repeat & PAD_DOWN) {
            menuPlaySound(1);
            D_801F4100.w30[0]++;
        }
        if (pressedAlone(PAD_OK)) {
            menuPlaySound(8);
            if (D_801F4100.w30[0] == 0) {
                D_801F4100.page = PAGE_FORMATTING;
                D_801F3C78 = 0;
                D_801F3C98 = 0;
            } else {
                D_801F3CBC[0] = D_801F3CBC[1] = 0;
                D_801F4688 = 0;
                D_801F4100.page = D_801F3C8C;
            }
            cardSetMessages(D_801F4100.page);
        }
        if (D_801F4100.w30[0] < 0) {
            D_801F4100.w30[0] = 1;
        } else if (D_801F4100.w30[0] >= 2) {
            D_801F4100.w30[0] = 0;
        }
        {
            s32 dy; /* FAKE: keeps the constant with the row offset */

            menuDrawCursor(x1 + 0x10E, y1 + (dy = D_801F4100.w30[0] * 22 + 0x20), 1, D_8007EE0C + 4);
        }
        menuDrawPart(x1, y1, D_801F4000[0], 0x56, D_8007EE0C + 4, 0, 0x808080);
        menuDrawText(menuMessage(D_800E6968, D_801F3CB0 + 0x35), x1 + 8, y1 + 12, 0x808080);
        menuDrawPart(x1 + 0x108, y1 + 0x10, D_801F4000[0], 0x57, D_8007EE0C + 4, 0, 0x808080);
        menuDrawText("YES", x1 + 0x126, y1 + 0x20, 0x808080);
        menuDrawText("NO", x1 + 0x126, y1 + 0x36, 0x808080);
        break;
    case PAGE_FORMATTING:
    case PAGE_FORMATTED:
        if ((D_801F3CBC[D_801F3CB0] & 4) && (D_801F3CBC[D_801F3CB0] & 0x10)) {
            cardSync(0, &e1[0], &e1[1]);
            D_801F3CA4 = 0;
            D_801F4100.page = PAGE_SAVING;
            D_801F3C6C = 1;
            cardSetMessages(D_801F4100.page);
        }
        menuDrawPart(x0, y0, D_801F4000[0], 0x55, D_8007EE0C + 4, 0, 0x808080);
        menuDrawText(menuMessage(D_800E6968, D_801F3CB0 + 0x37), x0 + 8, y0 + 12, 0x808080);
        menuDrawPart(x1, y1, D_801F4000[0], 0x56, D_8007EE0C + 4, 0, 0x808080);
        menuDrawText(menuMessage(D_800E6968, 0x2B), x1 + 8, y1 + 12, 0x808080);
        if (func_800DC930() != 0 && D_801F3C98 == 0) {
            cardSync(0, &e2[0], &e2[1]);
            D_801F3CA4 = 0;
            if (_card_format(D_801F3CB0 << 4) != 0) {
                D_801F3CC4 = 0;
                D_801F3CBC[D_801F3CB0] = 0;
                D_801F3C98 = 1;
                D_801F4100.page++;
            } else {
                D_801F4100.page = PAGE_FORMAT_FAILED;
                D_801F3C78 = 0;
                cardSetMessages(D_801F4100.page);
            }
        }
        break;
    case PAGE_NO_CARD:
    case PAGE_SAVE_FAILED:
    case PAGE_LOAD_FAILED:
    case PAGE_DAMAGED:
    case PAGE_NO_DATA:
    case PAGE_FORMAT_FAILED:
    case PAGE_FULL:
        if (pressedAlone(PAD_OK) || D_801F3C78 >= 181) {
            cardSync(0, &e3[0], &e3[1]);
            D_801F3CA4 = 0;
            D_801F4100.delay = 10;
            D_801F3CBC[0] = D_801F3CBC[1] = 0;
            D_801F4688 = 0;
            D_801F3C68 = 0;
            D_801F3C6C = 0;
            D_801F3C70 = 0;
            D_801F3C74 = 0;
            D_801F3CA8 = 0;
            D_801F4100.page = D_801F3C8C;
            cardSetMessages(D_801F4100.page);
        }
        D_801F3C78++;
        menuDrawPart(x1, y1, D_801F4000[0], 0x56, D_8007EE0C + 4, 0, 0x808080);
        switch (D_801F4100.page) {
        case PAGE_NO_CARD:
            menuDrawText(menuMessage(D_800E6968, D_801F3CB0 + 0x39), x1 + 8, y1 + 12, 0x808080);
            break;
        case PAGE_SAVE_FAILED:
            menuDrawText(menuMessage(D_800E6968, D_801F3CB0 + 0x3B), x1 + 8, y1 + 12, 0x808080);
            break;
        case PAGE_LOAD_FAILED:
            menuDrawText(menuMessage(D_800E6968, D_801F3CB0 + 0x3D), x1 + 8, y1 + 12, 0x808080);
            break;
        case PAGE_DAMAGED:
            menuDrawText(menuMessage(D_800E6968, D_801F3CB0 + 0x3F), x1 + 8, y1 + 12, 0x808080);
            break;
        case PAGE_NO_DATA:
            menuDrawText(menuMessage(D_800E6968, D_801F3CB0 + 0x41), x1 + 8, y1 + 12, 0x808080);
            break;
        case PAGE_FORMAT_FAILED:
            menuDrawText(menuMessage(D_800E6968, D_801F3CB0 + 0x43), x1 + 8, y1 + 12, 0x808080);
            break;
        case PAGE_FULL:
            menuDrawText(menuMessage(D_800E6968, D_801F3CB0 + 0x45), x1 + 8, y1 + 12, 0x808080);
            break;
        }
        break;
    }
    if (D_801F4470 != 0) {
        D_801F4470--;
    }
    if (D_801F4100.page == PAGE_START) {
        func_800DC308();
    } else {
        func_800DC318();
    }
    if (D_801F31A4 == 0) {
        cardDrawColumn(D_801F4100.item, D_8007EE0C + 5, 1, 0);
    } else if (D_801F31A4 < 3) {
        menuDrawPart(0x40, 0x50, D_801F44B4, 1, D_8007EE0C + 20, 0, 0x808080);
        menuDrawPart(0, 0xE2, D_801F44B4, 2, D_8007EE0C + 20, 0, 0x808080);
    }
    if (D_801F3C6C != 0 && D_801F3CA4 == 0 && D_801F3C78 >= 16) {
        cardSync(0, &e4[0], &e4[1]);
        cardButtonsOff();
        D_801F3CA4 = 0;
        D_801F3CAC = 0;
        D_801F3C74 = savePack();
        if (D_801F3C6C == 2) {
            saveWrite(strtoul(&D_801F46D0[D_801F4B98[D_801F3C68][D_801F3CB0]][D_801F3CB0].name[18], &D_801F4100.end, 0), (s32)&D_801F46D0[D_801F4B98[D_801F3C68][D_801F3CB0]][D_801F3CB0]);
        } else {
            saveWrite(cardFreeNumber(), 0);
        }
        D_801F3C6C = 0;
    }
    if (D_801F3C70 != 0 && D_801F3CA4 == 0) {
        D_801F3CBC[D_801F3CB0] |= 0x14;
        D_801F3C70 = 0;
        saveLoad(D_801F4B98[D_801F3C68][D_801F3CB0]);
    }
    switch (D_801F4100.page) {
    case PAGE_CHECK:
    case PAGE_FORMATTED:
        if (D_801F4100.page == PAGE_CHECK && D_801F3C78 < 5) {
            break;
        }
        cardReadHeader();
        cardReadTable();
        cardListFiles();
        if (D_801F3CBC[D_801F3CB0] == 0) {
            cardCheck();
        }
        if (D_801F3CC4 >= 11) {
            D_801F4100.page = PAGE_NO_CARD;
            cardSetMessages(D_801F4100.page);
            cardSync(0, &e5[0], &e5[1]);
            D_801F3CA4 = 0;
        }
        if (D_801F3CBC[D_801F3CB0] & 8) {
            if (D_801F4100.item == 0) {
                D_801F3CBC[D_801F3CB0] |= 0x20;
                D_801F46C8[D_801F3CB0] = 0;
            } else {
                D_801F4100.page = PAGE_NO_DATA;
                cardSetMessages(D_801F4100.page);
            }
        }
        break;
    case PAGE_SAVE:
    case PAGE_OVERWRITE:
    case PAGE_LOAD:
    case PAGE_FORMAT:
    case PAGE_FORMATTING:
        cardCheck();
        if ((!(D_801F3CBC[D_801F3CB0] & 0x10) || D_801F3CBC[D_801F3CB0] == 0) && D_801F3CC4 >= 11) {
            D_801F4100.page = PAGE_NO_CARD;
            cardSetMessages(D_801F4100.page);
            cardSync(0, &e6[0], &e6[1]);
            D_801F3CA4 = 0;
        }
        break;
    }
    if (cardSync(1, &e7[0], &e7[1]) != 0) {
        cardHandle(e7[0], e7[1]);
        D_801F3CA0++;
    }
    if (D_801F319C != 0) {
        D_801F4100.item = 2;
        D_801F3CBC[0] = D_801F3CBC[1] = 0;
        D_801F4688 = 0;
        if (D_801F31A4 == 0) {
            func_8003D504(D_801F44B8);
        }
        func_8003D504(D_801F4480[0]);
        func_8003D504(D_801F4480[1]);
        func_8003D504(D_801F4480[2]);
        func_8003D504(D_801F44E4);
        cardSync(0, &e8[0], &e8[1]);
        cardStop();
        D_801F4100.firstPage = 0;
        D_801F3190 = 1;
        if (D_801F31A4 == 1) {
            func_8001AA04(1);
        } else {
            func_8001AA04(3);
        }
        D_800641B8 = D_801F3C68;
        D_800641BC = D_801F3CB0;
        return -1;
    }
    if (pressedAlone(PAD_CANCEL) && D_801F4100.delay == 0) {
        switch (D_801F4100.page) {
        case PAGE_START:
            menuPlaySound(6);
            D_801F4100.item = 2;
            D_801F3CBC[0] = D_801F3CBC[1] = 0;
            D_801F4688 = 0;
            func_8003D504(D_801F4480[0]);
            func_8003D504(D_801F4480[1]);
            func_8003D504(D_801F4480[2]);
            func_8003D504(D_801F44E4);
            cardSync(0, &e9[0], &e9[1]);
            cardStop();
            D_801F4100.item = 5;
            D_801F3190 = 1;
            D_800641B8 = D_801F3C68;
            D_800641BC = D_801F3CB0;
            return 1;
        case PAGE_SLOT:
            menuPlaySound(6);
            D_801F3CBC[0] = D_801F3CBC[1] = 0;
            D_801F4688 = 0;
            if (D_801F31A4 == 0) {
                D_801F4100.page = D_801F3C8C;
                cardSetMessages(D_801F4100.page);
                break;
            }
            func_8003D504(D_801F4480[0]);
            func_8003D504(D_801F4480[1]);
            func_8003D504(D_801F4480[2]);
            func_8003D504(D_801F44E4);
            cardSync(0, &e10[0], &e10[1]);
            cardStop();
            D_800641B8 = D_801F3C68;
            D_800641BC = D_801F3CB0;
            return 1;
        case PAGE_SAVE:
        case PAGE_LOAD:
            menuPlaySound(6);
            D_801F3CBC[0] = D_801F3CBC[1] = 0;
            D_801F4688 = 0;
            D_801F4100.page = D_801F3C8C;
            cardSetMessages(D_801F4100.page);
            break;
        }
    }
    func_800DC950();
    if (D_801F4100.delay != 0) {
        D_801F4100.delay--;
    }
    return 0;
}

/* A stream of bits: start. */
void bitsBegin(void *p) {
    D_801F44C0 = p;
    D_801F44C4 = (u8 *)p + 4;
    D_801F44C8 = 0;
}

/* End: put the length in front. */
void bitsEnd(void *p) {
    *D_801F44C0 = D_801F44C8;
    D_801F44C8 = 0;
}

/* Read n bits. */
s32 bitsRead(s32 a) {
    s32 r = 0;
    s32 sh = 0;
    s32 n = a;
    s32 b, k, v, m;

    while (n > 0) {
        b = D_801F44C8 & 7;
        v = (D_801F44C4[D_801F44C8 >> 3] >> b) & D_801F3D20[b];
        k = 8 - b;
        n -= k;
        m = v;
        if (n < 0) {
            k += n;
            m = D_801F3D28[k];
            m &= v;
        }
        r |= m << sh;
        D_801F44C8 += k;
        sh += k;
    }
    return r;
}

/* Write n bits. */
void bitsWrite(s32 v, s32 n) {
    while (n > 0) {
        u8 *p = D_801F44C4;
        u32 pos = D_801F44C8;
        s32 sh = pos & 7;
        u8 *m = &D_801F3D28[sh];
        s32 k = 8 - sh;

        p += pos >> 3;
        n -= k;
        *p = (*p & *m) | (v << sh);
        if (n < 0) {
            k += n;
        }
        v >>= k;
        D_801F44C8 += k;
    }
}

/* Handlers of the four events of a card: done, ... */
void cardEventDone(void) {
    D_801F44D0[0] = 1;
}

/* ... an error, ... */
void cardEventError(void) {
    D_801F44D0[1] = 1;
}

/* ... a new card, ... */
void cardEventNew(void) {
    D_801F44D0[3] = 1;
}

/* ... no answer. */
void cardEventTimeout(void) {
    D_801F44D0[2] = 1;
}

/* Which of them has come, 0 to 3; -1: none. */
s32 cardEventGet(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_801F44D0[i] == 1) {
            D_801F44D0[i] = 0;
            return i;
        }
    }
    return -1;
}

/* Forget the events so far. */
void cardEventsForget(void) {
    s32 i;

    D_801F3D30 = 0;
    for (i = 3; i >= 0; i--) {
        D_801F44D0[i] = 0;
    }
    UnDeliverEvent(SwCARD, EvSpIOE);
    UnDeliverEvent(SwCARD, EvSpERROR);
    UnDeliverEvent(SwCARD, EvSpTIMOUT);
    UnDeliverEvent(SwCARD, EvSpNEW);
}

/* Wait for an event of the hardware. */
s32 cardEventWait(void) {
    while (1) {
        if (TestEvent(D_801F4B80) == 1) {
            return 0;
        }
        if (TestEvent(D_801F4B84) == 1) {
            return 1;
        }
        if (TestEvent(D_801F4B88) == 1) {
            return 2;
        }
        if (TestEvent(D_801F4B8C) == 1) {
            return 3;
        }
    }
}
