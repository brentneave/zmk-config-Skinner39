![](https://web-api.textin.com/ocr_image/external/a8fbeec7ad58d1c1.jpg)

## Skinner39

Skinner39は、Yawkeeさん制作のkeyballにインスピレーションを受けて開発した、OLED搭載の無線分割キーボードです。ブレードランナー2049のファンとして、映画に登場する近未来的な廃墟の街並みと空飛ぶクルマをイメージソースとしてSkinner39を設計しました。組み立てガイドは、こちらとなります：https://aeolian-melon-437.notion.site/Skinner39-1a14484f44ee80c3916ad98ebab79145

##  商品詳細

·完全無線（MS88SF2）

· ZMK studio & ZMK firmware

·OLEDディスプレイ搭載

·ロープロ·ハイプロファイル対応＊1

·34mm·25mmトラックボール搭載可能＆専用ケース

·トラボ位置調整可能な3Dプリントケース

·背面リセットボタン、Bluetooth ON／OFFスイッチ搭載

·超薄型リチウムバッテリー＊2

·マグネット式テンティング機能

##  内容物

·完成品左右セット（キー数：39キー）

·MS88SF2モジュール

·はんだ済み基板2枚＊3

·本体ケース

·トッププレート

·25mm／34mmのトラックボールケース（セラミックス支持球付き）

·25mm/34mmトラックボール

·省電力トラックボールセンサー

·電源スイッチ

·ダイオード

·ネジ2種

·スペーサー

·ゴム足

## 注意事項

＊1 Choc v1、Choc v2、MX軸のすべてに対応していますが、Choc V1を使用する場合は専用キートップを購入するか、3Dプリントでキートップを作成する必要があります。

＊2リチウムイオンバッテリーの取り扱いには十分な安全注意が必要です。取り扱いの不備による事故·損害等について、当方は一切の責任を負いかねますのでご了承ください。バッテリーの安全に関する詳細は、以下のサイトをご確認ください。

https://www.baj.r.jp/battery/safety/safety16.html

＊3 Choc V1、V2、MX軸対応のソケットは実装済みです。ロープロとハイプロファイルの両方の軸を好みに合わせ使用したい場合は、それぞれに対応したケースとプレートを別途ご購入してください。

## 設定ガイド

### Custom keymap

![Skinner39 keymap layers](keymap.svg)

Small labels indicate hold actions or identify sticky, lock and toggle choices; ▽ means the binding is inherited from a lower layer, and unshaded blank keys are disabled. Shading indicates a typical held layer activator; layers can also be locked.

- Tap the middle left thumb for Enter or the middle right thumb for Space. Hold either middle thumb for NAV and trackball scrolling; releasing a held NAV thumb returns to BASE, clearing previously active layers.
- On BASE, tap Z or / normally, or hold either for the combined layer menu and sticky-modifier layer. On LAYERS, tap the right home-row pinky to return to BASE.
- While holding the menu, select a layer on the right home row: N = NAV, E = NUM, I = SYM. On the row below, M = Bluetooth, comma = FN and dot toggles SNIPE. Release the menu key to keep the selected layer locked. On the left home row, A, R, S or T applies one-shot Shift, Ctrl, Alt or GUI, respectively.
- SNIPE slows trackball movement until toggled off, another layer is selected from the menu, or you return to BASE. Scrolling takes priority over SNIPE while NAV is active.
- Moving the trackball outside NAV switches to MOUSE, including from LAYERS, SYM or NUM, preserving SNIPE if active. MOUSE stays active until another layer is selected.
- On MOUSE, S is left-click and R is right-click; hold a middle thumb to scroll. The other home-row modifiers pass through; Left Alt and Left Ctrl are unavailable on MOUSE.
- On SYM, shifted numbers occupy the same left-hand positions as numbers on NUM, with home-row hold modifiers preserved. Dot is at the quote position. The thumb keys inherit their base bindings on all layers.
- On NUM, the digits use keypad keycodes, with 0 on the left-pinky home key (A position). Depending on the host, Num Lock may need to be enabled for numeric input. The right home row provides keypad +, -, *, and / while retaining the home-row hold modifiers; = is on the bottom right pinky key.
- ZMK Studio saved keymap changes can override the firmware keymap; reset them in Studio if necessary, especially after the layer order changes.

To regenerate the picture with [keymap-drawer](https://github.com/caksoylar/keymap-drawer) 0.23.0:

```sh
keymap -c keymap-drawer.config.yaml parse -z config/skinner39.keymap -c 10 \
  -l COLEMAK BT SNIPE SYM NUM MOUSE FN NAV LAYERS SCROLL |
  keymap -c keymap-drawer.config.yaml draw -j config/skinner39.json -o keymap.svg - \
    -s COLEMAK BT NAV SYM NUM MOUSE FN LAYERS
```

 Skinner39の設定方法

·左手側がメインユニットです。

·USB接続は左手側で行ってください。

·なお、右手のみをPCに接続した場合、キーボードは動作しません。

·PCのBluetooth一覧に表示される［Skinner39］を選択して接続します。

·接続が完了すると、両手のOLEDに「Wi-Fi」マークと接続設備「番号」が表示されます。

#  Bluetooth接続ができない場合

1．［bt＿clr］キーと［2］キーを同時に押して、再度無線接続を試みてください。

2．接続できない時、リセットボタン（ケース背面の丸いボタン）を1回押してリセットします。

3．その後、再度［bt＿clr］キーと［2］キーを押して、無線接続を行ってください。

<!-- 0 symbol_layer |SYM --- 1 Skp 6kp 6kp 6kp 6kp 6kp 5kp Skp 2 ! @ # &#36; % Y U 1 O P 3 6bt 6bt 6bt Strons 6kp Skp 6kp 4 BT_CLR BT_SEL O BT_SEL 1 BT_SEL 2 H J K 5kp Skp L ; (BT_CLR)Clear profile 5 Strons Gtrans Gtrans Gtrons Strans Skp Skp 6kp Skp 6kp 6 N M , / + Strans Gtrons Strons 6kp 1 Gtrans Strans Strans 6kp  -->
![](https://web-api.textin.com/ocr_image/external/9f48b8ead660bd21.jpg)

##  設定を間違えてしまった場合

1． ZMK GitHub Actionsで再度フォークし、ファームウェアをダウンロードします。

2．両手のキーボードをUSB接続します。

3． リセットボタンを押すと、PCに「keyball」というデバイスが表示されます。

4．Keyballにリセットファイルを貼り付けます。

5．リセット完了となります。

