#include "menu.h"

/* The screen for saving and loading. */

/* Set the memory card screen's message lines for state id. */
void cardSetMessages(s32 page) {
    s32 base = 0x20;
    DrawBuffer *buffer;

    textQueueClear();
    switch (page) {
    case PAGE_START:
        textQueueAdd("\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xC9\x83\x66\x81\x5B\x83\x5E\x82\xF0", 0x64); /* メモリーカードにデータを */
        textQueueAdd("\x83\x5A\x81\x5B\x83\x75\x82\xB5\x82\xDC\x82\xB7\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x65); /* セーブします */
        textQueueAdd("\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xA9\x82\xE7\x83\x66\x81\x5B\x83\x5E", 0x66); /* メモリーカードからデータ */
        textQueueAdd("\x82\xF0\x83\x8D\x81\x5B\x83\x68\x82\xB5\x82\xDC\x82\xB7\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x67); /* をロードします */
        textQueueAdd("\x83\x66\x81\x5B\x83\x5E\x82\xF0\x95\xCA\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B", 0x68); /* データを別のメモリーカー */
        textQueueAdd("\x83\x68\x82\xC9\x83\x52\x83\x73\x81\x5B\x82\xB5\x82\xDC\x82\xB7\x81\x40\x81\x40\x81\x40\x81\x40", 0x69); /* ドにコピーします */
        textQueueAdd("\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xA9\x82\xE7\x83\x66\x81\x5B\x83\x5E", 0x6A); /* メモリーカードからデータ */
        textQueueAdd("\x82\xF0\x8F\xC1\x8B\x8E\x82\xB5\x82\xDC\x82\xB7\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x6B); /* を消去します */
        /* fall through */
    case PAGE_SLOT:
        textQueueAdd("\x8E\x67\x97\x70\x82\xB7\x82\xE9\x8D\xB7\x8D\x9E\x8C\xFB\x82\xF0\x91\x49\x91\xF0\x82\xB5\x82\xC4", base + 0x20); /* 使用する差込口を選択して */
        textQueueAdd("\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x21); /* ください */
        textQueueAdd("\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x81\x40", base + 0x22); /* メモリーカード差込口１ */
        textQueueAdd("\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x81\x40", base + 0x23); /* メモリーカード差込口２ */
        break;
    case PAGE_CHECK:
        textQueueAdd("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xF0", base + 0x20); /* 差込口１のメモリーカードを */
        textQueueAdd("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xF0", base + 0x21); /* 差込口２のメモリーカードを */
        textQueueAdd("\x83\x60\x83\x46\x83\x62\x83\x4E\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7", base + 0x22); /* チェックしています */
        textQueueAdd("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x81\x41\x82\x51\x8B\xA4\x82\xC9\x83\x81\x83\x82\x83\x8A\x81\x5B", base + 0x23); /* 差込口１、２共にメモリー */
        textQueueAdd("\x83\x4A\x81\x5B\x83\x68\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x24); /* カード、 */
        textQueueAdd("\x83\x52\x83\x93\x83\x67\x83\x8D\x81\x5B\x83\x89\x82\xCC\x94\xB2\x82\xAB\x8D\xB7\x82\xB5\x8B\x79", base + 0x25); /* コントローラの抜き差し及 */
        textQueueAdd("\x82\xD1\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x26); /* び、 */
        textQueueAdd("\x83\x66\x83\x42\x83\x58\x83\x4E\x83\x4A\x83\x6F\x81\x5B\x82\xF0\x8A\x4A\x82\xAF\x82\xC8\x82\xA2", base + 0x27); /* ディスクカバーを開けない */
        textQueueAdd("\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x28); /* でください */
        break;
    case PAGE_SAVE:
        textQueueAdd("\x83\x74\x83\x40\x83\x43\x83\x8B\x82\xF0\x91\x49\x91\xF0\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3", base + 0x20); /* ファイルを選択してくださ */
        textQueueAdd("\x82\xA2\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x21); /* い */
        textQueueAdd("\x91\xBC\x82\xCC\x83\x51\x81\x5B\x83\x80\x82\xCC\x83\x66\x81\x5B\x83\x5E\x82\xC5\x82\xB7\x81\x40", base + 0x22); /* 他のゲームのデータです */
        textQueueAdd("\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x23); /*  */
        textQueueAdd("\x82\x85\x82\x8D\x82\x90\x82\x94\x82\x99\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x24); /* ｅｍｐｔｙ */
        break;
    case PAGE_SAVING:
        textQueueAdd("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xC9", base + 0x20); /* 差込口１のメモリーカードに */
        textQueueAdd("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xC9", base + 0x21); /* 差込口２のメモリーカードに */
        textQueueAdd("\x83\x5A\x81\x5B\x83\x75\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81\x42", base + 0x22); /* セーブしています。 */
        textQueueAdd("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x81\x41\x82\x51\x8B\xA4\x82\xC9\x83\x81\x83\x82\x83\x8A\x81\x5B", base + 0x23); /* 差込口１、２共にメモリー */
        textQueueAdd("\x83\x4A\x81\x5B\x83\x68\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x24); /* カード、 */
        textQueueAdd("\x83\x52\x83\x93\x83\x67\x83\x8D\x81\x5B\x83\x89\x82\xCC\x94\xB2\x82\xAB\x8D\xB7\x82\xB5\x8B\x79", base + 0x25); /* コントローラの抜き差し及 */
        textQueueAdd("\x82\xD1\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x26); /* び、 */
        textQueueAdd("\x83\x66\x83\x42\x83\x58\x83\x4E\x83\x4A\x83\x6F\x81\x5B\x82\xF0\x8A\x4A\x82\xAF\x82\xC8\x82\xA2", base + 0x27); /* ディスクカバーを開けない */
        textQueueAdd("\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x28); /* でください */
        break;
    case PAGE_OVERWRITE:
        textQueueAdd("\x88\xC8\x91\x4F\x82\xCC\x83\x74\x83\x40\x83\x43\x83\x8B\x93\xE0\x97\x65\x82\xCD\x8F\xC1\x82\xA6\x82\xC4", base + 0x20); /* 以前のファイル内容は消えて */
        textQueueAdd("\x82\xB5\x82\xDC\x82\xA2\x82\xDC\x82\xB7\x82\xAA\x81\x41\x82\xE6\x82\xEB\x82\xB5\x82\xA2\x82\xC5\x82\xB7\x82\xA9\x81\x48", base + 0x21); /* しまいますが、よろしいですか？ */
        break;
    case PAGE_LOAD:
        textQueueAdd("\x83\x74\x83\x40\x83\x43\x83\x8B\x82\xF0\x91\x49\x91\xF0\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3", base + 0x20); /* ファイルを選択してくださ */
        textQueueAdd("\x82\xA2\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x21); /* い */
        textQueueAdd("\x91\xBC\x82\xCC\x83\x51\x81\x5B\x83\x80\x82\xCC\x83\x66\x81\x5B\x83\x5E\x82\xC5\x82\xB7\x81\x40", base + 0x22); /* 他のゲームのデータです */
        textQueueAdd("\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x23); /*  */
        textQueueAdd("\x83\x66\x81\x5B\x83\x5E\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x81\x42\x81\x40\x81\x40", base + 0x24); /* データがありません。 */
        textQueueAdd("\x82\xB1\x82\xCC\x83\x66\x81\x5B\x83\x5E\x82\xCD\x81\x41\x8A\xF9\x82\xC9\x8B\xAD\x82\xAD\x82\xC4", base + 0x28); /* このデータは、既に強くて */
        textQueueAdd("\x83\x52\x83\x93\x83\x65\x83\x42\x83\x6A\x83\x85\x81\x5B\x82\xB3\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81\x42", base + 0x29); /* コンティニューされています。 */
        textQueueAdd("\x82\xB1\x82\xCC\x83\x66\x81\x5B\x83\x5E\x82\xCD\x81\x41\x83\x52\x83\x93\x83\x76\x83\x8A\x81\x5B", base + 0x2A); /* このデータは、コンプリー */
        textQueueAdd("\x83\x67\x82\xB3\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81\x42", base + 0x2B); /* トされています。 */
        break;
    case PAGE_LOADING:
        textQueueAdd("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xA9", base + 0x20); /* 差込口１のメモリーカードか */
        textQueueAdd("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xA9", base + 0x21); /* 差込口２のメモリーカードか */
        textQueueAdd("\x82\xE7\x83\x8D\x81\x5B\x83\x68\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7", base + 0x22); /* らロードしています */
        textQueueAdd("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x81\x41\x82\x51\x8B\xA4\x82\xC9\x83\x81\x83\x82\x83\x8A\x81\x5B", base + 0x23); /* 差込口１、２共にメモリー */
        textQueueAdd("\x83\x4A\x81\x5B\x83\x68\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x24); /* カード、 */
        textQueueAdd("\x83\x52\x83\x93\x83\x67\x83\x8D\x81\x5B\x83\x89\x82\xCC\x94\xB2\x82\xAB\x8D\xB7\x82\xB5\x8B\x79", base + 0x25); /* コントローラの抜き差し及 */
        textQueueAdd("\x82\xD1\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x26); /* び、 */
        textQueueAdd("\x83\x66\x83\x42\x83\x58\x83\x4E\x83\x4A\x83\x6F\x81\x5B\x82\xF0\x8A\x4A\x82\xAF\x82\xC8\x82\xA2", base + 0x27); /* ディスクカバーを開けない */
        textQueueAdd("\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x28); /* でください */
        break;
    case PAGE_FORMAT:
        textQueueAdd("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCD", base + 0x20); /* 差込口１のメモリーカードは */
        textQueueAdd("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCD", base + 0x21); /* 差込口２のメモリーカードは */
        textQueueAdd("\x83\x74\x83\x48\x81\x5B\x83\x7D\x83\x62\x83\x67\x82\xB3\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB9\x82\xF1\x81\x42", base + 0x22); /* フォーマットされていません。 */
        textQueueAdd("\x83\x74\x83\x48\x81\x5B\x83\x7D\x83\x62\x83\x67\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48", base + 0x23); /* フォーマットしますか？ */
        break;
    case PAGE_FORMATTING:
        textQueueAdd("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xF0", base + 0x20); /* 差込口１のメモリーカードを */
        textQueueAdd("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xF0", base + 0x21); /* 差込口２のメモリーカードを */
        textQueueAdd("\x83\x74\x83\x48\x81\x5B\x83\x7D\x83\x62\x83\x67\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7", base + 0x22); /* フォーマットしています */
        textQueueAdd("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x81\x41\x82\x51\x8B\xA4\x82\xC9\x83\x81\x83\x82\x83\x8A\x81\x5B", base + 0x23); /* 差込口１、２共にメモリー */
        textQueueAdd("\x83\x4A\x81\x5B\x83\x68\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x24); /* カード、 */
        textQueueAdd("\x83\x52\x83\x93\x83\x67\x83\x8D\x81\x5B\x83\x89\x82\xCC\x94\xB2\x82\xAB\x8D\xB7\x82\xB5\x8B\x79", base + 0x25); /* コントローラの抜き差し及 */
        textQueueAdd("\x82\xD1\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x26); /* び、 */
        textQueueAdd("\x83\x66\x83\x42\x83\x58\x83\x4E\x83\x4A\x83\x6F\x81\x5B\x82\xF0\x8A\x4A\x82\xAF\x82\xC8\x82\xA2", base + 0x27); /* ディスクカバーを開けない */
        textQueueAdd("\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", base + 0x28); /* でください */
        textQueueAdd("", base + 0x29); /*  */
        break;
    case PAGE_NO_CARD:
        textQueueAdd("\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xC9", base + 0x20); /* メモリーカード差込口１に */
        textQueueAdd("\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xC9", base + 0x21); /* メモリーカード差込口２に */
        textQueueAdd("\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xAA", base + 0x22); /* メモリーカードが */
        textQueueAdd("\x82\xB3\x82\xB3\x82\xC1\x82\xC4\x82\xA2\x82\xDC\x82\xB9\x82\xF1\x81\x42", base + 0x23); /* ささっていません。 */
        gCardFrames = 0;
        break;
    case PAGE_SAVE_FAILED:
        textQueueAdd("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x20); /* 差込口１のメモリーカードの */
        textQueueAdd("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x21); /* 差込口２のメモリーカードの */
        textQueueAdd("\x83\x5A\x81\x5B\x83\x75\x82\xC9\x8E\xB8\x94\x73\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81\x42", base + 0x22); /* セーブに失敗しました。 */
        textQueueAdd("\x8D\xC4\x93\x78\x82\xE2\x82\xE8\x82\xC8\x82\xA8\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x42", base + 0x23); /* 再度やりなおしてください。 */
        gCardFrames = 0;
        break;
    case PAGE_LOAD_FAILED:
        textQueueAdd("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x20); /* 差込口１のメモリーカードの */
        textQueueAdd("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x21); /* 差込口２のメモリーカードの */
        textQueueAdd("\x83\x8D\x81\x5B\x83\x68\x82\xC9\x8E\xB8\x94\x73\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81\x42", base + 0x22); /* ロードに失敗しました。 */
        textQueueAdd("\x8D\xC4\x93\x78\x82\xE2\x82\xE8\x82\xC8\x82\xA8\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x42", base + 0x23); /* 再度やりなおしてください。 */
        gCardFrames = 0;
        break;
    case PAGE_DAMAGED:
        textQueueAdd("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x20); /* 差込口１のメモリーカードの */
        textQueueAdd("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x21); /* 差込口２のメモリーカードの */
        textQueueAdd("\x83\x5A\x81\x5B\x83\x75\x83\x66\x81\x5B\x83\x5E\x82\xAA\x89\xF3\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81\x42", base + 0x22); /* セーブデータが壊れています。 */
        gCardFrames = 0;
        break;
    case PAGE_NO_DATA:
        textQueueAdd("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xC9", base + 0x20); /* 差込口１のメモリーカードに */
        textQueueAdd("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xC9", base + 0x21); /* 差込口２のメモリーカードに */
        textQueueAdd("\x83\x5A\x81\x5B\x83\x75\x83\x66\x81\x5B\x83\x5E\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB9\x82\xF1", base + 0x23); /* セーブデータがありません */
        gCardFrames = 0;
        break;
    case PAGE_FORMAT_FAILED:
        textQueueAdd("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x20); /* 差込口１のメモリーカードの */
        textQueueAdd("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x21); /* 差込口２のメモリーカードの */
        textQueueAdd("\x83\x74\x83\x48\x81\x5B\x83\x7D\x83\x62\x83\x67\x82\xC9\x8E\xB8\x94\x73\x82\xB5\x82\xDC\x82\xB5\x82\xBD", base + 0x22); /* フォーマットに失敗しました */
        gCardFrames = 0;
        break;
    case PAGE_FULL:
        textQueueAdd("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x50\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x20); /* 差込口１のメモリーカードの */
        textQueueAdd("\x8D\xB7\x8D\x9E\x8C\xFB\x82\x51\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC", base + 0x21); /* 差込口２のメモリーカードの */
        textQueueAdd("\x8B\xF3\x82\xAB\x83\x75\x83\x8D\x83\x62\x83\x4E\x82\xAA\x95\x73\x91\xAB\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7", base + 0x22); /* 空きブロックが不足しています */
        gCardFrames = 0;
        break;
    }
    gDrawBuffers->draw.clip.x = 0;
    gDrawBuffers->draw.clip.y = 0;
    gDrawBuffers->draw.clip.w = 0x280;
    gDrawBuffers->draw.clip.h = 0x1C0;
    buffer = &gDrawBuffers[1];
    buffer->draw.clip.x = 0;
    buffer->draw.clip.y = 0;
    buffer->draw.clip.w = 0x280;
    buffer->draw.clip.h = 0x1C0;
}

/* Draw the frame of the cursor around block n. */
void cardDrawBlockFrame(s32 left, s32 top, s32 n, void *ot) {
    LINE_F4 *line4;
    LINE_F2 *line2;
    s32 x = left + n * 34 + 8;
    s32 y = top + 0xE;

    if (n >= 8) {
        x = left + (n - 8) * 34 + 8;
        y = top + 0x30;
    }
    line4 = (LINE_F4 *)gPacket;
    gPacket = (u8 *)(line4 + 1);
    setLineF4(line4);
    line4->x0 = x - 1;
    line4->y0 = y - 1;
    line4->x1 = x + 0x20;
    line4->y1 = y - 1;
    line4->x2 = x + 0x20;
    line4->y2 = y + 0x20;
    line4->x3 = x - 1;
    line4->y3 = y + 0x20;
    setRGB0(line4, 0xFF, 0xFF, 0xFF);
    AddPrim(ot, line4);
    line2 = (LINE_F2 *)gPacket;
    gPacket = (u8 *)(line2 + 1);
    setLineF2(line2);
    line2->x0 = x - 1;
    line2->y0 = y + 0x20;
    line2->x1 = x - 1;
    line2->y1 = y - 1;
    setRGB0(line2, 0xFF, 0xFF, 0xFF);
    AddPrim(ot, line2);
}

/* Does this block hold a saved game of ours? */
s32 cardBlockIsOurs(s32 block) {
    return strstr(gCardFiles[gCardFileOfBlock[block][gCard]][gCard].name, "USCHRO") != 0;
}

/* First save slot number (0-14) not used by a file on the card, or -1. */
s32 cardFreeNumber(void) {
    s32 use[0xF];
    s32 i;

    for (i = 0xE; i >= 0; i--) {
        use[i] = 0;
    }
    for (i = 0; i < gCardBlocksUsed[gCard]; i++) {
        if (cardBlockIsOurs(i) != 0) {
            use[strtoul(&gCardFiles[gCardFileOfBlock[i][gCard]][gCard].name[18], &gMenu.end, 0)] = 1;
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
    s32 i, column, dy, col;

    for (i = 0; i < gCardBlocksUsed[gCard]; i++) {
        column = i;
        dy = 0;
        col = 0x404040;
        if (i >= 8) {
            column = i - 8;
            dy = 0x22;
        }
        if (i == sel) {
            col = 0x808080;
        }
        if (cardBlockIsOurs(i) == 0) {
            s32 offsetY = dy + 0xE;

            cardDrawFileIcon(x + column * 34 + 8, y + offsetY, 0, ot, col);
        } else {
            s32 offsetY = dy + 0xE;

            cardDrawFileIcon(x + column * 34 + 8, y + offsetY, strtoul(gCardFiles[gCardFileOfBlock[i][gCard]][gCard].name + 18, &gMenu.end, 0) + 1, ot, col);
        }
    }
    cardDrawBlockFrame(x, y, sel, ot);
}

/* Draw the progress bar. It only counts frames. */
void cardDrawProgress(s32 x, s32 y, void *ot) {
    POLY_G4 *polys[2];
    POLY_G4 *poly;
    s32 i;

    menuDrawPart(x, y, gMenuWindowParts[0], 0x51, ot, 0, 0x808080);
    for (i = 0; i < 2; i++) {
        poly = (POLY_G4 *)gPacket;
        polys[i] = poly;
        gPacket = (u8 *)(poly + 1);
        setlen(polys[i], 8);
        do { /* FAKE: only steers register allocation */
            polys[i]->code = 0x38;
        } while (0);
        polys[i]->x0 = x + 8;
        polys[i]->y0 = y + i * 4 + 0xE;
        polys[i]->x1 = x + (((u32)(gCardProgressShown * 5) >> 2) + 8);
        polys[i]->y1 = y + i * 4 + 0xE;
        polys[i]->x2 = x + 8;
        polys[i]->y2 = y + i * 4 + 0x12;
        polys[i]->x3 = x + (((u32)(gCardProgressShown * 5) >> 2) + 8);
        polys[i]->y3 = y + i * 4 + 0x12;
        if (i != 0) {
            polys[i]->r2 = 0xFF;
            polys[i]->g2 = 0x6C;
            polys[i]->b2 = 0x6C;
            polys[i]->r3 = 0xFF;
            polys[i]->g3 = 0x6C;
            polys[i]->b3 = 0x6C;
            polys[i]->r0 = 0xFF;
            polys[i]->g0 = 0xE4;
            polys[i]->b0 = 0xE4;
            polys[i]->r1 = 0xFF;
            polys[i]->g1 = 0xE4;
            polys[i]->b1 = 0xE4;
        } else {
            polys[0]->r0 = 0xFF;
            polys[0]->g0 = 0x6C;
            polys[0]->b0 = 0x6C;
            polys[0]->r1 = 0xFF;
            polys[0]->g1 = 0x6C;
            polys[0]->b1 = 0x6C;
            polys[0]->r2 = 0xFF;
            polys[0]->g2 = 0xE4;
            polys[0]->b2 = 0xE4;
            polys[0]->r3 = 0xFF;
            polys[0]->g3 = 0xE4;
            polys[0]->b3 = 0xE4;
        }
        AddPrim(ot, polys[i]);
    }
}

/* Draw the summary of a saved game. */
void cardDrawSummary(s32 x, s32 y, s32 block, void *ot) {
    u8 buf[16];
    u8 name[16];
    u8 textLow[8], textMid[8], textHigh[8];
    s32 i, j, level, b, sec, min, hours;
    u32 playTime, mon;
    s32 low, mid, high;

    name[12] = 0;
    name[13] = 0;
    bitsBegin(gCardHeaders[gCardFileOfBlock[block][gCard]].info);
    for (i = 0; i < 12; i++) {
        name[i] = bitsRead(8);
    }
    for (i = 0; i < 3; i++) {
        gCardPortraits[i] = bitsRead(8);
    }
    playTime = bitsRead(0x20);
    mon = bitsRead(0x20);
    level = bitsRead(8);
    b = bitsRead(0x10);
    gCardPlusState = bitsRead(2);
    bitsEnd(gCardHeaders[gCardFileOfBlock[block][gCard]].info);
    if (gCardPlusState != 0 && gMenuKind == 2) {
        return;
    }
    if (textQueueAllDone() != 0) {
        switch (gCardTextsShown) {
        case 0:
            gCardTextsShown = 1;
            break;
        case 1:
            gCardTextsShown = 2;
            break;
        }
    }
    cardDrawPortraits(x + 4, y + 0xC, gOt + 4);
    formatText(buf, "%2d", level & 0xFF);
    if (gCardPlusState & 1) {
        menuDrawPart(x + 0x130, y + 0x14, gMenuWindowParts[0], 6, ot, 0, 0x108080);
        menuDrawDigits(x + 0x13E, y + 0x15, buf, ot, 0x108080);
    } else {
        menuDrawPart(x + 0x130, y + 0x14, gMenuWindowParts[0], 6, ot, 0, 0x808080);
        menuDrawDigits(x + 0x13E, y + 0x15, buf, ot, 0x808080);
    }
    sec = playTime / 60;
    min = sec / 60;
    sec = sec % 60;
    hours = min / 60;
    min = min % 60;
    menuDrawPart(x + 0x161, y + 0xE, gMenuWindowParts[0], 0x24, ot, 0, 0x808080);
    formatText(buf, "%03d:%02d:%02d", hours, min, sec);
    menuDrawSmallDigitsWhite(x + 0x181, y + 0xE, buf, ot);
    formatText(buf, "%9d", mon);
    low = mon % 1000;
    mid = mon / 1000 % 1000;
    high = mon / 1000 / 1000 % 1000;
    memcpy(buf, "           ", 12);
    if (mid == 0 && high == 0) {
        formatText(textLow, "%3d", low);
    } else {
        formatText(textLow, "%03d", low);
    }
    if (high == 0) {
        formatText(textMid, "%3d", mid);
    } else {
        formatText(textMid, "%03d", mid);
    }
    formatText(textHigh, "%3d", high);
    buf[8] = textLow[0];
    buf[9] = textLow[1];
    buf[10] = textLow[2];
    if (mid > 0 || high > 0) {
        buf[4] = textMid[0];
        buf[5] = textMid[1];
        buf[6] = textMid[2];
        buf[7] = ',';
        if (high > 0) {
            buf[0] = textHigh[0];
            buf[1] = textHigh[1];
            buf[2] = textHigh[2];
            buf[3] = ',';
        }
    }
    menuDrawSmallDigitsWhite(x + 0x168, y + 0x1C, buf, ot);
    menuDrawPart(x + 0x1C0, y + 0x1C, gMenuWindowParts[0], 0x21, ot, 0, 0x808080);
    if (gCardTextsShown >= 2) {
        j = 0;
        do {
        } while (*(u8 *)(gStoryNames[j++] + (s32)gStoryNames) <= b);
        j -= 2;
        menuDrawText((u8 *)(gStoryNames[j] + (s32)gStoryNames + 1), x + 0xC8, y + 0x26, 0x808080);
        menuDrawName(name, x + 0xC8, y + 0x10, 0x808080);
    }
}

/* Load the three portraits, once those of the last file are out of the way. */
void cardLoadPortraits(s32 first, s32 second, s32 third) {
    if (gCardFileChanged != 0) {
        if (filesLoading() != 0) {
            if (gCardPortraitsStop == 0) {
                filesCancel();
                gCardPortraitsStop = 1;
            }
        } else {
            gCardPortraitsLeft = 0;
            gCardFileChanged = 0;
            gCardPortraitsStop = 0;
            fileSetDirectory(5);
            if (first != 0xFF) {
                gCardPortraitLoads[0].file = first + 0x736;
                gCardPortraitLoads[0].dst = gCardPortraitFiles[0];
                gCardPortraitsLeft++;
            }
            if (second != 0xFF) {
                gCardPortraitLoads[1].file = second + 0x736;
                gCardPortraitLoads[1].dst = gCardPortraitFiles[1];
                gCardPortraitsLeft++;
            }
            if (third != 0xFF) {
                gCardPortraitLoads[2].file = third + 0x736;
                gCardPortraitLoads[2].dst = gCardPortraitFiles[2];
                gCardPortraitsLeft++;
            }
            gCardPortraitCount = gCardPortraitsLeft;
            gCardPortraitLoads[gCardPortraitsLeft].dst = 0;
            fileListLoad(gCardPortraitLoads, 0);
        }
    }
}

/* Upload one waiting page per call; 0 once none are left. */
s32 cardUploadPortraits(void) {
    cardLoadPortraits(gCardPortraits[0], gCardPortraits[1], gCardPortraits[2]);
    if (gCardPortraitsLeft == 0) {
        return 0;
    }
    if (gCardPortraitsStop == 0 && filesLoading() == 0 && gCardTextsShown >= 2) {
        timToVram(gCardPortraitFiles[gCardPortraitsLeft - 1], 0, gCardPortraitsLeft + 0x1C0, 0x2C0, (gCardPortraitsLeft - 1) << 6);
        gCardPortraitsLeft--;
    }
    return 1;
}

/* Draw the portraits. */
void cardDrawPortraits(s32 x, s32 y, void *ot) {
    POLY_FT4 *polys[4];
    POLY_FT4 *t;
    s32 i;

    if (cardUploadPortraits() == 0) {
        for (i = 0; i < gCardPortraitCount; i++) {
            polys[i] = t = (POLY_FT4 *)gPacket;
            gPacket = (u8 *)(t + 1);
            polys[i]->x0 = x + i * 64;
            polys[i]->y0 = y;
            polys[i]->x1 = x + i * 64 + 64;
            polys[i]->y1 = y;
            polys[i]->x2 = x + i * 64;
            polys[i]->y2 = y + 0x40;
            polys[i]->x3 = x + i * 64 + 64;
            polys[i]->y3 = y + 0x40;
            polys[i]->u0 = 0;
            polys[i]->v0 = i * 64;
            polys[i]->u1 = 0x40;
            polys[i]->v1 = i * 64;
            polys[i]->u2 = 0;
            polys[i]->v2 = i * 64 + 0x40;
            polys[i]->u3 = 0x40;
            polys[i]->v3 = i * 64 + 0x40;
            polys[i]->tpage = GetTPage(1, 0, 0x2C0, 0);
            polys[i]->clut = (i + 0x1C1) << 6;
            polys[i]->r0 = 0x80;
            polys[i]->g0 = 0x80;
            polys[i]->b0 = 0x80;
            setlen(polys[i], 9);
            polys[i]->code = 0x2C;
            AddPrim(ot, polys[i]);
        }
    }
}

/* Move the cursor over the blocks, two rows of 8 and 7. */
void cardMoveCursor(void) {
    if (gPadRepeat & PAD_LEFT) {
        menuPlaySound(1);
        gCardBlock--;
        if (gCardBlock < 0) {
            gCardBlock = 0xE;
        }
        gCardTextsShown = 0;
        gCardFileChanged = 1;
    }
    if (gPadRepeat & PAD_RIGHT) {
        menuPlaySound(1);
        gCardBlock++;
        if (gCardBlock >= 0xF) {
            gCardBlock = 0;
        }
        gCardTextsShown = 0;
        gCardFileChanged = 1;
    }
    if (gPadRepeat & PAD_DOWN) {
        menuPlaySound(1);
        if (gCardBlock < 7) {
            gCardBlock += 8;
        } else if (gCardBlock >= 8) {
            gCardBlock -= 8;
        }
        gCardTextsShown = 0;
        gCardFileChanged = 1;
    }
    if (gPadRepeat & PAD_UP) {
        menuPlaySound(1);
        if (gCardBlock < 7) {
            gCardBlock += 8;
        } else if (gCardBlock >= 8) {
            gCardBlock -= 8;
        }
        gCardTextsShown = 0;
        gCardFileChanged = 1;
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
    s32 event0[2], event1[2], event2[2], event3[2], event4[2], event5[2], event6[2], event7[2], event8[2], event9[2], e10[2];
    s32 helpX, helpY, askX, askY, blocksX, blocksY, summaryX, summaryY;
    s32 i, j, k, n, done, g;
    Menu *menu = &gMenu;

    gCardDelay = 0;
    askY = 0x140;
    helpX = 0x58;
    askX = 0x8A;
    helpY = 0x10A;
    blocksX = 0x42;
    blocksY = 0x54;
    summaryX = 0x54;
    summaryY = 0xE6;
    if (textQueueAllDone() == 0) {
        menu->delay = 4;
    }
    menu->frames++;
    if (menu->frames >= 3) {
        SetDispMask(1);
    }
    switch (menu->page) {
    case PAGE_START:
        if (PAD.repeat & PAD_UP) {
            menuPlaySound(1);
            gMenu.item--;
        }
        if (PAD.repeat & PAD_DOWN) {
            menuPlaySound(1);
            gMenu.item++;
        }
        if (pressedAlone(PAD_OK)) {
            if (gSaveForbidden == 0 || gMenu.item != 0) {
                if (textQueueAllDone() != 0) {
                    menuPlaySound(8);
                    gMenu.page++;
                    cardSetMessages(gMenu.page);
                }
            } else {
                menuPlaySound(24);
            }
        }
        if (gMenu.item < 0) {
            gMenu.item = 1;
        } else if (gMenu.item >= 2) {
            gMenu.item = 0;
        }
        menuDrawPart(helpX, helpY, gMenuWindowParts[0], 0x55, gOt + 4, 0, 0x808080);
        menuDrawText(menuMessage(gMenuTexts, gMenu.item + 0x26), helpX + 8, helpY + 12, 0x808080);
        break;
    case PAGE_SLOT:
        if (PAD.repeat & PAD_UP) {
            menuPlaySound(1);
            gCard--;
            gMenu.delay = 2;
        }
        if (PAD.repeat & PAD_DOWN) {
            menuPlaySound(1);
            gCard++;
            gMenu.delay = 2;
        }
        if (pressedAlone(PAD_OK)) {
            menuPlaySound(8);
            gMenu.page++;
            gCardStates[gCard] = 0;
            gCardFailures = 0;
            cardSetMessages(gMenu.page);
            gCardProgress = 0;
            gCardProgressShown = 0;
            gCardFrames = 0;
        }
        if (gCard < 0) {
            gCard = 1;
        } else if (gCard >= 2) {
            gCard = 0;
        }
        {
            s32 dy; /* FAKE: keeps the constant with the row offset */

            menuDrawCursor(askX + 0x40, askY + (dy = gCard * 18 + 0x1E), 1, gOt + 4);
        }
        if (gMenuKind == 0) {
            menuDrawPart(helpX, helpY, gMenuWindowParts[0], 0x55, gOt + 4, 0, 0x808080);
            menuDrawText(menuMessage(gMenuTexts, gMenu.item + 0x26), helpX + 8, helpY + 12, 0x808080);
        }
        menuDrawPart(askX, askY, gMenuWindowParts[0], 0x56, gOt + 4, 0, 0x808080);
        menuDrawText(menuMessage(gMenuTexts, 0x28), askX + 8, askY + 12, 0x808080);
        break;
    case PAGE_CHECK:
        if ((gCardStates[gCard] & 0x20) && gCardProgressShown == 0xFF) {
            menuPlaySound(8);
            gMenu.page = (gMenu.item + 1) << 4;
            if (gMenu.page == PAGE_SAVE) {
                done = 0;
                if (gCardBlocksUsed[gCard] == 15) {
                    for (i = 0; i < gCardBlocksUsed[gCard]; i++) {
                        if (cardBlockIsOurs(i) != 0) {
                            done = 1;
                        }
                    }
                } else {
                    done = 1;
                }
                if (done == 0) {
                    gMenu.page = PAGE_FULL;
                }
            } else {
                for (k = 0, g = 0; k < gCardBlocksUsed[gCard]; k++) {
                    if (cardBlockIsOurs(k) != 0) {
                        g = 1;
                    }
                }
                if (g == 0) {
                    gMenu.page = PAGE_NO_DATA;
                }
            }
            cardSetMessages(gMenu.page);
            gCardTextsShown = 0;
            gCardFileChanged = 1;
            gCardProgress = 0;
            gCardProgressShown = 0;
            gCardFrames = 0;
        } else {
            cardDrawProgress(helpX + 0x80, helpY - 0x20, gOt + 4);
            if ((gCardStates[gCard] & 0x10) || (gCardStates[gCard] & 8)) {
                if (gCardStates[gCard] & 8) {
                    gCardBlocksUsed[gCard] = 15;
                }
                gCardProgress += (16 - gCardBlocksUsed[gCard]) * 1500;
                if (gCardProgress > 0xFF00) {
                    gCardProgress = 0xFF00;
                }
                gCardProgressShown = gCardProgress >> 8;
            }
            gCardFrames++;
            menuDrawPart(helpX, helpY, gMenuWindowParts[0], 0x55, gOt + 4, 0, 0x808080);
            menuDrawText(menuMessage(gMenuTexts, gCard + 0x29), helpX + 8, helpY + 12, 0x808080);
            menuDrawPart(askX, askY, gMenuWindowParts[0], 0x56, gOt + 4, 0, 0x808080);
            menuDrawText(menuMessage(gMenuTexts, 0x2B), askX + 8, askY + 12, 0x808080);
        }
        break;
    case PAGE_SAVE:
        menuDrawPart(blocksX, blocksY, gMenuWindowParts[0], gCard + 0x52, gOt + 4, 0, 0x808080);
        menuDrawPart(summaryX, summaryY, gMenuWindowParts[0], 0x54, gOt + 4, 0, 0x808080);
        if (textQueueAllDone() != 0) {
            {
                DrawBuffer *buffer0 = &gDrawBuffers[0];
                DrawBuffer *buffer1 = &gDrawBuffers[1];

                buffer0->draw.clip.x = 0;
                buffer0->draw.clip.y = 0;
                buffer0->draw.clip.w = 0x280;
                buffer0->draw.clip.h = askY - 4;
                buffer1->draw.clip.x = 0;
                buffer1->draw.clip.y = 0;
                buffer1->draw.clip.w = 0x280;
                buffer1->draw.clip.h = askY - 4;
            }
        } else {
            menuDrawPart(askX, askY, gMenuWindowParts[0], 0x56, gOt + 4, 0, 0x808080);
            menuDrawText(menuMessage(gMenuTexts, 0x2C), askX + 8, askY + 12, 0x808080);
        }
        cardDrawBlocks(blocksX, blocksY, gCardBlock, gOt + 4);
        cardMoveCursor();
        if (gCardBlock < gCardBlocksUsed[gCard]) {
            if (cardBlockIsOurs(gCardBlock) != 0) {
                cardDrawSummary(summaryX, summaryY, gCardBlock, gOt + 4);
                formatText(buf, "%2d", strtoul(&gCardFiles[gCardFileOfBlock[gCardBlock][gCard]][gCard].name[18], &gMenu.end, 0) + 1);
                menuDrawSmallDigitsWhite(summaryX + 0x30, summaryY - 2, buf, gOt + 4);
            } else {
                menuDrawText(menuMessage(gMenuTexts, 0x2D), summaryX + 8, summaryY + 12, 0x808080);
            }
            if (pressedAlone(PAD_OK)) {
                if (cardBlockIsOurs(gCardBlock) != 0) {
                    menuPlaySound(8);
                    gMenu.page = PAGE_OVERWRITE;
                    gMenu.line[0] = 1;
                    cardSetMessages(gMenu.page);
                } else {
                    menuPlaySound(24);
                }
            }
        } else {
            menuDrawText(menuMessage(gMenuTexts, 0x2E), summaryX + 8, summaryY + 12, 0x808080);
            if (pressedAlone(PAD_OK)) {
                menuPlaySound(8);
                if (gCardStates[gCard] & 8) {
                    gMenu.page = PAGE_FORMAT;
                    gMenu.line[0] = 1;
                } else {
                    gMenu.page++;
                    gCardSaves = 1;
                }
                cardSetMessages(gMenu.page);
            }
        }
        break;
    case PAGE_SAVING:
        menuDrawPart(blocksX, blocksY, gMenuWindowParts[0], gCard + 0x52, gOt + 4, 0, 0x808080);
        cardDrawBlocks(blocksX, blocksY, gCardBlock, gOt + 4);
        menuDrawPart(helpX, helpY, gMenuWindowParts[0], 0x55, gOt + 4, 0, 0x808080);
        menuDrawText(menuMessage(gMenuTexts, gCard + 0x2F), helpX + 8, helpY + 12, 0x808080);
        menuDrawPart(askX, askY, gMenuWindowParts[0], 0x56, gOt + 4, 0, 0x808080);
        menuDrawText(menuMessage(gMenuTexts, 0x2B), askX + 8, askY + 12, 0x808080);
        i = gCardBlock;
        n = 0;
        if (i >= 8) {
            i -= 8;
            n = 0x22;
        }
        {
            s32 dy; /* FAKE: keeps the constant with the row offset */

            cardDrawFileIcon(blocksX + i * 34 + 8, blocksY + (dy = n + 14), cardFreeNumber() + 1, gOt + 4, 0x808080);
        }
        cardDrawProgress(helpX + 0x80, helpY - 0x20, gOt + 4);
        if (gCardFrames >= 51) {
            gCardProgress += 0x400;
            if (gCardProgress > 0xFF00) {
                gCardProgress = 0xFF00;
            }
            gCardProgressShown = gCardProgress >> 8;
        }
        gCardFrames++;
        if (gDevMachine | gDevEndlessElements) {
            formatText(buf, "%4d", gCardPackedSize);
            menuDrawDigitsWhite(summaryX, summaryY - 0x20, buf, gOt + 5);
        }
        if (gCardSaves == 0) {
            if (gCardError != 0) {
                cardButtonsOn();
                gMenu.page = PAGE_SAVE_FAILED;
                gCardFrames = 0;
                cardSetMessages(gMenu.page);
                gCardError = 0;
                saveFree();
            } else if (gCardBusyWith == 0 && gCardProgressShown >= 0xFF) {
                cardSync(0, &event0[0], &event0[1]);
                gCardBusyWith = 0;
                gCardProgressShown = 0;
                gCardStates[0] = gCardStates[1] = 0;
                gCardProgressShown = 0;
                gMenu.page = gCardPageBack;
                menuPlaySoundVoices(0x19, 0x20);
                menuPlaySoundVoices(0x76, 0x40);
                gMenuResult = 1;
                saveFree();
                cardButtonsOn();
                cardSetMessages(gMenu.page);
            }
        }
        break;
    case PAGE_OVERWRITE:
        if (PAD.repeat & PAD_UP) {
            menuPlaySound(1);
            gMenu.line[0]--;
        }
        if (PAD.repeat & PAD_DOWN) {
            menuPlaySound(1);
            gMenu.line[0]++;
        }
        if (pressedAlone(PAD_OK)) {
            menuPlaySound(8);
            if (gMenu.line[0] == 0) {
                gCardSaves = 2;
                gMenu.page = PAGE_SAVING;
                gCardFrames = 0;
            } else {
                gMenu.page = PAGE_SAVE;
                gCardTextsShown = 0;
                gCardFileChanged = 1;
                gCardProgress = 0;
                gCardProgressShown = 0;
                gCardFrames = 0;
            }
            cardSetMessages(gMenu.page);
        }
        if (gMenu.line[0] < 0) {
            gMenu.line[0] = 1;
        } else if (gMenu.line[0] >= 2) {
            gMenu.line[0] = 0;
        }
        menuDrawPart(blocksX, blocksY, gMenuWindowParts[0], gCard + 0x52, gOt + 4, 0, 0x808080);
        cardDrawBlocks(blocksX, blocksY, gCardBlock, gOt + 4);
        menuDrawPart(summaryX, summaryY, gMenuWindowParts[0], 0x54, gOt + 4, 0, 0x808080);
        cardDrawSummary(summaryX, summaryY, gCardBlock, gOt + 4);
        formatText(buf2, "%2d", strtoul(&gCardFiles[gCardFileOfBlock[gCardBlock][gCard]][gCard].name[18], &gMenu.end, 0) + 1);
        menuDrawSmallDigitsWhite(summaryX + 0x30, summaryY - 2, buf2, gOt + 4);
        {
            s32 dy; /* FAKE: keeps the constant with the row offset */

            menuDrawCursor(askX + 0x10E, askY + (dy = gMenu.line[0] * 22 + 0x20), 1, gOt + 4);
        }
        menuDrawPart(askX, askY, gMenuWindowParts[0], 0x56, gOt + 4, 0, 0x808080);
        menuDrawText(menuMessage(gMenuTexts, 0x31), askX + 8, askY + 12, 0x808080);
        menuDrawPart(askX + 0x108, askY + 0x10, gMenuWindowParts[0], 0x57, gOt + 4, 0, 0x808080);
        menuDrawText("YES", askX + 0x126, askY + 0x20, 0x808080);
        menuDrawText("NO", askX + 0x126, askY + 0x36, 0x808080);
        break;
    case PAGE_LOAD:
        menuDrawPart(blocksX, blocksY, gMenuWindowParts[0], gCard + 0x52, gOt + 4, 0, 0x808080);
        menuDrawPart(summaryX, summaryY, gMenuWindowParts[0], 0x54, gOt + 4, 0, 0x808080);
        if (textQueueAllDone() != 0) {
            {
                DrawBuffer *buffer0 = &gDrawBuffers[0];
                DrawBuffer *buffer1 = &gDrawBuffers[1];

                buffer0->draw.clip.x = 0;
                buffer0->draw.clip.y = 0;
                buffer0->draw.clip.w = 0x280;
                buffer0->draw.clip.h = askY - 4;
                buffer1->draw.clip.x = 0;
                buffer1->draw.clip.y = 0;
                buffer1->draw.clip.w = 0x280;
                buffer1->draw.clip.h = askY - 4;
            }
        } else {
            menuDrawPart(askX, askY, gMenuWindowParts[0], 0x56, gOt + 4, 0, 0x808080);
            menuDrawText(menuMessage(gMenuTexts, 0x2C), askX + 8, askY + 12, 0x808080);
        }
        cardDrawBlocks(blocksX, blocksY, gCardBlock, gOt + 4);
        cardMoveCursor();
        if (gCardBlock < gCardBlocksUsed[gCard]) {
            if (cardBlockIsOurs(gCardBlock) != 0) {
                cardDrawSummary(summaryX, summaryY, gCardBlock, gOt + 4);
                formatText(buf3, "%2d", strtoul(&gCardFiles[gCardFileOfBlock[gCardBlock][gCard]][gCard].name[18], &gMenu.end, 0) + 1);
                menuDrawSmallDigitsWhite(summaryX + 0x30, summaryY - 2, buf3, gOt + 4);
                if ((gCardPlusState & 1) && gMenuKind == 2) {
                    menuDrawText(menuMessage(gMenuTexts, 0x85), summaryX + 8, summaryY + 12, 0x808080);
                } else if ((gCardPlusState & 2) && gMenuKind == 2) {
                    menuDrawText(menuMessage(gMenuTexts, 0x84), summaryX + 8, summaryY + 12, 0x808080);
                }
            } else {
                menuDrawText(menuMessage(gMenuTexts, 0x2D), summaryX + 8, summaryY + 12, 0x808080);
            }
            if (pressedAlone(PAD_OK)) {
                if (cardBlockIsOurs(gCardBlock) != 0 && (gCardPlusState == 0 || gMenuKind != 2)) {
                    menuPlaySound(8);
                    gMenu.page++;
                    cardSetMessages(gMenu.page);
                    gCardLoads = 1;
                    gCardSoundPlayed = 0;
                } else {
                    menuPlaySound(24);
                }
            }
        } else {
            if (pressedAlone(PAD_OK)) {
                menuPlaySound(24);
            }
            menuDrawText(menuMessage(gMenuTexts, 0x32), summaryX + 8, summaryY + 12, 0x808080);
        }
        break;
    case PAGE_LOADING:
        menuDrawPart(blocksX, blocksY, gMenuWindowParts[0], gCard + 0x52, gOt + 4, 0, 0x808080);
        cardDrawBlocks(blocksX, blocksY, gCardBlock, gOt + 4);
        menuDrawPart(helpX, helpY, gMenuWindowParts[0], 0x55, gOt + 4, 0, 0x808080);
        menuDrawText(menuMessage(gMenuTexts, gCard + 0x33), helpX + 8, helpY + 12, 0x808080);
        menuDrawPart(askX, askY, gMenuWindowParts[0], 0x56, gOt + 4, 0, 0x808080);
        menuDrawText(menuMessage(gMenuTexts, 0x2B), askX + 8, askY + 12, 0x808080);
        cardDrawProgress(helpX + 0x80, helpY - 0x20, gOt + 4);
        if (gCardFrames >= 51) {
            gCardProgress += 0x438;
            if (gCardProgress > 0xFF00) {
                gCardProgress = 0xFF00;
            }
            gCardProgressShown = gCardProgress >> 8;
        }
        gCardFrames++;
        if (gCardProgressShown >= 0xFF && gCardSoundPlayed == 0) {
            menuPlaySoundVoices(0x19, 0x20);
            menuPlaySoundVoices(0x76, 0x40);
            gCardSoundPlayed = 1;
        }
        if (gCardLoads == 0 && gCardBusyWith == 0 && gCardLoadResult == 1 && gCardProgressShown >= 0xFF) {
            gMenu.page = gCardPageBack;
            cardSetMessages(gMenu.page);
            gMenuGameLoaded = 1;
            gPartyCount = 0;
            for (j = 0; j < 3; j++) {
                if (gSave.party[j] < 0x2C) {
                    gPartyCount++;
                }
            }
        }
        if (gCardLoads == 0 && gCardBusyWith == 0 && gCardLoadResult != 1) {
            if (gCardLoadResult == 0) {
                gMenu.page = PAGE_LOAD_FAILED;
            } else {
                gMenu.page = PAGE_DAMAGED;
            }
            cardSetMessages(gMenu.page);
        }
        break;
    case PAGE_FORMAT:
        if (PAD.repeat & PAD_UP) {
            menuPlaySound(1);
            gMenu.line[0]--;
        }
        if (PAD.repeat & PAD_DOWN) {
            menuPlaySound(1);
            gMenu.line[0]++;
        }
        if (pressedAlone(PAD_OK)) {
            menuPlaySound(8);
            if (gMenu.line[0] == 0) {
                gMenu.page = PAGE_FORMATTING;
                gCardFrames = 0;
                gCardFormatStarted = 0;
            } else {
                gCardStates[0] = gCardStates[1] = 0;
                gCardProgressShown = 0;
                gMenu.page = gCardPageBack;
            }
            cardSetMessages(gMenu.page);
        }
        if (gMenu.line[0] < 0) {
            gMenu.line[0] = 1;
        } else if (gMenu.line[0] >= 2) {
            gMenu.line[0] = 0;
        }
        {
            s32 dy; /* FAKE: keeps the constant with the row offset */

            menuDrawCursor(askX + 0x10E, askY + (dy = gMenu.line[0] * 22 + 0x20), 1, gOt + 4);
        }
        menuDrawPart(askX, askY, gMenuWindowParts[0], 0x56, gOt + 4, 0, 0x808080);
        menuDrawText(menuMessage(gMenuTexts, gCard + 0x35), askX + 8, askY + 12, 0x808080);
        menuDrawPart(askX + 0x108, askY + 0x10, gMenuWindowParts[0], 0x57, gOt + 4, 0, 0x808080);
        menuDrawText("YES", askX + 0x126, askY + 0x20, 0x808080);
        menuDrawText("NO", askX + 0x126, askY + 0x36, 0x808080);
        break;
    case PAGE_FORMATTING:
    case PAGE_FORMATTED:
        if ((gCardStates[gCard] & 4) && (gCardStates[gCard] & 0x10)) {
            cardSync(0, &event1[0], &event1[1]);
            gCardBusyWith = 0;
            gMenu.page = PAGE_SAVING;
            gCardSaves = 1;
            cardSetMessages(gMenu.page);
        }
        menuDrawPart(helpX, helpY, gMenuWindowParts[0], 0x55, gOt + 4, 0, 0x808080);
        menuDrawText(menuMessage(gMenuTexts, gCard + 0x37), helpX + 8, helpY + 12, 0x808080);
        menuDrawPart(askX, askY, gMenuWindowParts[0], 0x56, gOt + 4, 0, 0x808080);
        menuDrawText(menuMessage(gMenuTexts, 0x2B), askX + 8, askY + 12, 0x808080);
        if (textQueueAllDone() != 0 && gCardFormatStarted == 0) {
            cardSync(0, &event2[0], &event2[1]);
            gCardBusyWith = 0;
            if (_card_format(gCard << 4) != 0) {
                gCardFailures = 0;
                gCardStates[gCard] = 0;
                gCardFormatStarted = 1;
                gMenu.page++;
            } else {
                gMenu.page = PAGE_FORMAT_FAILED;
                gCardFrames = 0;
                cardSetMessages(gMenu.page);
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
        if (pressedAlone(PAD_OK) || gCardFrames >= 181) {
            cardSync(0, &event3[0], &event3[1]);
            gCardBusyWith = 0;
            gMenu.delay = 10;
            gCardStates[0] = gCardStates[1] = 0;
            gCardProgressShown = 0;
            gCardBlock = 0;
            gCardSaves = 0;
            gCardLoads = 0;
            gCardPackedSize = 0;
            gCardStep = 0;
            gMenu.page = gCardPageBack;
            cardSetMessages(gMenu.page);
        }
        gCardFrames++;
        menuDrawPart(askX, askY, gMenuWindowParts[0], 0x56, gOt + 4, 0, 0x808080);
        switch (gMenu.page) {
        case PAGE_NO_CARD:
            menuDrawText(menuMessage(gMenuTexts, gCard + 0x39), askX + 8, askY + 12, 0x808080);
            break;
        case PAGE_SAVE_FAILED:
            menuDrawText(menuMessage(gMenuTexts, gCard + 0x3B), askX + 8, askY + 12, 0x808080);
            break;
        case PAGE_LOAD_FAILED:
            menuDrawText(menuMessage(gMenuTexts, gCard + 0x3D), askX + 8, askY + 12, 0x808080);
            break;
        case PAGE_DAMAGED:
            menuDrawText(menuMessage(gMenuTexts, gCard + 0x3F), askX + 8, askY + 12, 0x808080);
            break;
        case PAGE_NO_DATA:
            menuDrawText(menuMessage(gMenuTexts, gCard + 0x41), askX + 8, askY + 12, 0x808080);
            break;
        case PAGE_FORMAT_FAILED:
            menuDrawText(menuMessage(gMenuTexts, gCard + 0x43), askX + 8, askY + 12, 0x808080);
            break;
        case PAGE_FULL:
            menuDrawText(menuMessage(gMenuTexts, gCard + 0x45), askX + 8, askY + 12, 0x808080);
            break;
        }
        break;
    }
    if (gCardDelay != 0) {
        gCardDelay--;
    }
    if (gMenu.page == PAGE_START) {
        columnActive();
    } else {
        columnInactive();
    }
    if (gMenuKind == 0) {
        cardDrawColumn(gMenu.item, gOt + 5, 1, 0);
    } else if (gMenuKind < 3) {
        menuDrawPart(0x40, 0x50, gCardTitleParts, 1, gOt + 20, 0, 0x808080);
        menuDrawPart(0, 0xE2, gCardTitleParts, 2, gOt + 20, 0, 0x808080);
    }
    if (gCardSaves != 0 && gCardBusyWith == 0 && gCardFrames >= 16) {
        cardSync(0, &event4[0], &event4[1]);
        cardButtonsOff();
        gCardBusyWith = 0;
        gCardError = 0;
        gCardPackedSize = savePack();
        if (gCardSaves == 2) {
            saveWrite(strtoul(&gCardFiles[gCardFileOfBlock[gCardBlock][gCard]][gCard].name[18], &gMenu.end, 0), (s32)&gCardFiles[gCardFileOfBlock[gCardBlock][gCard]][gCard]);
        } else {
            saveWrite(cardFreeNumber(), 0);
        }
        gCardSaves = 0;
    }
    if (gCardLoads != 0 && gCardBusyWith == 0) {
        gCardStates[gCard] |= 0x14;
        gCardLoads = 0;
        saveLoad(gCardFileOfBlock[gCardBlock][gCard]);
    }
    switch (gMenu.page) {
    case PAGE_CHECK:
    case PAGE_FORMATTED:
        if (gMenu.page == PAGE_CHECK && gCardFrames < 5) {
            break;
        }
        cardReadHeader();
        cardReadTable();
        cardListFiles();
        if (gCardStates[gCard] == 0) {
            cardCheck();
        }
        if (gCardFailures >= 11) {
            gMenu.page = PAGE_NO_CARD;
            cardSetMessages(gMenu.page);
            cardSync(0, &event5[0], &event5[1]);
            gCardBusyWith = 0;
        }
        if (gCardStates[gCard] & 8) {
            if (gMenu.item == 0) {
                gCardStates[gCard] |= 0x20;
                gCardBlocksUsed[gCard] = 0;
            } else {
                gMenu.page = PAGE_NO_DATA;
                cardSetMessages(gMenu.page);
            }
        }
        break;
    case PAGE_SAVE:
    case PAGE_OVERWRITE:
    case PAGE_LOAD:
    case PAGE_FORMAT:
    case PAGE_FORMATTING:
        cardCheck();
        if ((!(gCardStates[gCard] & 0x10) || gCardStates[gCard] == 0) && gCardFailures >= 11) {
            gMenu.page = PAGE_NO_CARD;
            cardSetMessages(gMenu.page);
            cardSync(0, &event6[0], &event6[1]);
            gCardBusyWith = 0;
        }
        break;
    }
    if (cardSync(1, &event7[0], &event7[1]) != 0) {
        cardHandle(event7[0], event7[1]);
        gCardSyncCount++;
    }
    if (gMenuGameLoaded != 0) {
        gMenu.item = 2;
        gCardStates[0] = gCardStates[1] = 0;
        gCardProgressShown = 0;
        if (gMenuKind == 0) {
            memFree(gCardVramKept);
        }
        memFree(gCardPortraitFiles[0]);
        memFree(gCardPortraitFiles[1]);
        memFree(gCardPortraitFiles[2]);
        memFree(gCardHeaders);
        cardSync(0, &event8[0], &event8[1]);
        cardStop();
        gMenu.firstPage = 0;
        gMenuLeavesPage = 1;
        if (gMenuKind == 1) {
            startModeSet(1);
        } else {
            startModeSet(3);
        }
        gCardBlockLast = gCardBlock;
        gCardLast = gCard;
        return -1;
    }
    if (pressedAlone(PAD_CANCEL) && gMenu.delay == 0) {
        switch (gMenu.page) {
        case PAGE_START:
            menuPlaySound(6);
            gMenu.item = 2;
            gCardStates[0] = gCardStates[1] = 0;
            gCardProgressShown = 0;
            memFree(gCardPortraitFiles[0]);
            memFree(gCardPortraitFiles[1]);
            memFree(gCardPortraitFiles[2]);
            memFree(gCardHeaders);
            cardSync(0, &event9[0], &event9[1]);
            cardStop();
            gMenu.item = 5;
            gMenuLeavesPage = 1;
            gCardBlockLast = gCardBlock;
            gCardLast = gCard;
            return 1;
        case PAGE_SLOT:
            menuPlaySound(6);
            gCardStates[0] = gCardStates[1] = 0;
            gCardProgressShown = 0;
            if (gMenuKind == 0) {
                gMenu.page = gCardPageBack;
                cardSetMessages(gMenu.page);
                break;
            }
            memFree(gCardPortraitFiles[0]);
            memFree(gCardPortraitFiles[1]);
            memFree(gCardPortraitFiles[2]);
            memFree(gCardHeaders);
            cardSync(0, &e10[0], &e10[1]);
            cardStop();
            gCardBlockLast = gCardBlock;
            gCardLast = gCard;
            return 1;
        case PAGE_SAVE:
        case PAGE_LOAD:
            menuPlaySound(6);
            gCardStates[0] = gCardStates[1] = 0;
            gCardProgressShown = 0;
            gMenu.page = gCardPageBack;
            cardSetMessages(gMenu.page);
            break;
        }
    }
    textQueueStep();
    if (gMenu.delay != 0) {
        gMenu.delay--;
    }
    return 0;
}

/* A stream of bits: start. */
void bitsBegin(void *data) {
    gBitsStart = data;
    gBitsData = (u8 *)data + 4;
    gBitsCount = 0;
}

/* End: put the length in front. */
void bitsEnd(void *unused) {
    *gBitsStart = gBitsCount;
    gBitsCount = 0;
}

/* Read n bits. */
s32 bitsRead(s32 count) {
    s32 r = 0;
    s32 shift = 0;
    s32 n = count;
    s32 b, k, v, part;

    while (n > 0) {
        b = gBitsCount & 7;
        v = (gBitsData[gBitsCount >> 3] >> b) & gBitMasksHigh[b];
        k = 8 - b;
        n -= k;
        part = v;
        if (n < 0) {
            k += n;
            part = gBitMasksLow[k];
            part &= v;
        }
        r |= part << shift;
        gBitsCount += k;
        shift += k;
    }
    return r;
}

/* Write n bits. */
void bitsWrite(s32 v, s32 n) {
    while (n > 0) {
        u8 *place = gBitsData;
        u32 pos = gBitsCount;
        s32 shift = pos & 7;
        u8 *bitMasksLow = &gBitMasksLow[shift];
        s32 k = 8 - shift;

        place += pos >> 3;
        n -= k;
        *place = (*place & *bitMasksLow) | (v << shift);
        if (n < 0) {
            k += n;
        }
        v >>= k;
        gBitsCount += k;
    }
}

/* Handlers of the four events of a card: done, ... */
void cardEventDone(void) {
    gCardEventsArrived[0] = 1;
}

/* ... an error, ... */
void cardEventError(void) {
    gCardEventsArrived[1] = 1;
}

/* ... a new card, ... */
void cardEventNew(void) {
    gCardEventsArrived[3] = 1;
}

/* ... no answer. */
void cardEventTimeout(void) {
    gCardEventsArrived[2] = 1;
}

/* Which of them has come, 0 to 3; -1: none. */
s32 cardEventGet(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gCardEventsArrived[i] == 1) {
            gCardEventsArrived[i] = 0;
            return i;
        }
    }
    return -1;
}

/* Forget the events so far. */
void cardEventsForget(void) {
    s32 i;

    gCardEventsForgotten = 0;
    for (i = 3; i >= 0; i--) {
        gCardEventsArrived[i] = 0;
    }
    UnDeliverEvent(SwCARD, EvSpIOE);
    UnDeliverEvent(SwCARD, EvSpERROR);
    UnDeliverEvent(SwCARD, EvSpTIMOUT);
    UnDeliverEvent(SwCARD, EvSpNEW);
}

/* Wait for an event of the hardware. */
s32 cardEventWait(void) {
    while (1) {
        if (TestEvent(gCardHwDone) == 1) {
            return 0;
        }
        if (TestEvent(gCardHwError) == 1) {
            return 1;
        }
        if (TestEvent(gCardHwTimeout) == 1) {
            return 2;
        }
        if (TestEvent(gCardHwNew) == 1) {
            return 3;
        }
    }
}
