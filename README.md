# QtDarkStyle

QtDarkStyle は、Qt Widgets アプリケーションにダークテーマとライトテーマを適用する C++ 製のプラグインです。アプリケーションは起動時に `QPluginLoader` でプラグインを読み込み、[DarkStyleInterface](DarkStyleInterface.h) を通じてテーマを選択できます。

両テーマとも `QCommonStyle` を継承した [DarkStyle](plugin/DarkStyle.h) を使用します。配色に加え、ボタンの押下状態、チェックボックスの中間状態、表の選択範囲、ヘッダーのソート方向などを描き分けます。付属のサンプルアプリで各ウィジェットの外観を確認できます。

## ビルドと実行

C++17 対応のコンパイラ、qmake、Qt の Core・Gui・Widgets・Svg モジュールが必要です。テストには Qt Test も使用します。Linux で Qt 5.15.19 と Qt 6.12.1 を使って動作を確認しています。

### サンプルを起動する

Linux で Qt 6 を使う場合は、リポジトリのルートで次のコマンドを実行します。Qt 5 を使う場合は、以下の `qmake6` を Qt 5 用の `qmake` に置き換えてください。

```sh
mkdir -p build/plugin build/example
(cd build/plugin && qmake6 ../../DarkStylePlugin.pro && make -j4)
(cd build/example && qmake6 ../../DarkStyleExampleApp.pro && make -j4)
./_out/DarkStyleExampleApp
```

Linux では実行ファイルとプラグイン `libdarkstyleplugin.so` がともに `_out/` に生成されます。Qt のバージョンを切り替える際は、ビルドディレクトリを分け、プラグインとアプリを同じ Qt でビルドしてください。既定の出力先 `_out/` は共通です。

サンプルはダークテーマで起動します。ライトテーマを確認するには、[example/main.cpp](example/main.cpp) の `bool darkstyle = true;` を `bool darkstyle = false;` に変更し、サンプルを再ビルドします。

## 自分のアプリで使う

[DarkStyleInterface.h](DarkStyleInterface.h) をアプリからインクルードできるようにし、同じ Qt でビルドしたプラグインを実行ファイルと同じディレクトリに置きます。プラグインは実行時に読み込むため、アプリのリンク設定に追加する必要はありません。

`QApplication` を作成した後、最初のウィジェットを作成する前にテーマを適用します。

```cpp
#include "DarkStyleInterface.h"
#include <QApplication>
#include <QDebug>
#include <QPluginLoader>
#include <QPushButton>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QPluginLoader loader(QStringLiteral("darkstyleplugin"));
    QObject *instance = loader.instance();
    if (!instance) {
        qWarning() << loader.errorString();
    } else if (auto *plugin = qobject_cast<DarkStyleInterface *>(instance)) {
        plugin->applyDarkStyle(&app);
    } else {
        qWarning() << "DarkStyleInterface is unavailable";
    }

    QPushButton button(QStringLiteral("QtDarkStyle"));
    button.show();
    return app.exec();
}
```

ライトテーマには `plugin->applyLightStyle(&app)` を使います。どちらのメソッドもアプリケーション全体に作用します。テーマカラーやスクロールバーの幅を個別に調整する `setThemeColor()` と `setScrollBarExtent()` は、実装クラス `DarkStyle` のメソッドです。プラグインの公開インターフェースではダークとライトの切り替えを提供しています。

付属のサンプルはプラグインの読み込みに失敗しても既定のスタイルで起動します。テーマが反映されない場合は、`QT_DEBUG_PLUGINS=1 ./_out/DarkStyleExampleApp` で検索先や読み込みエラーを確認できます。

## テスト

リポジトリのルートから次のコマンドを実行します。`offscreen` を指定すると、ディスプレイのない環境でも描画テストを実行できます。

```sh
mkdir -p build/tests
(cd build/tests && qmake6 ../../tests/DarkStyleTest.pro && make -j4)
QT_QPA_PLATFORM=offscreen ./build/tests/DarkStyleTest
```

[テスト](tests/DarkStyleTest.cpp) はスタイルの実装を直接ビルドし、テーマ変更、描画キャッシュ、各ウィジェットの表示や寸法を検証します。プラグインの読み込みはサンプルアプリで確認できます。

## 主なファイル

| ファイル | 役割 |
|---|---|
| [DarkStyleInterface.h](DarkStyleInterface.h) | アプリがテーマを適用するための公開インターフェース |
| [plugin/DarkStylePlugin.cpp](plugin/DarkStylePlugin.cpp) | テーマに応じたスタイルの生成とアプリへの適用 |
| [plugin/DarkStyle.cpp](plugin/DarkStyle.cpp) | パレットの生成、ウィジェットの描画、寸法の計算 |
| [plugin/MyCommonStyle.h](plugin/MyCommonStyle.h) | テーマの定義とスタイル共通の処理 |
| [plugin/NinePatch.cpp](plugin/NinePatch.cpp) | ボタンやスクロールバーの画像を、枠の形を保ちながら伸縮する処理 |
| [resources.qrc](resources.qrc) | [darktheme/](darktheme/) の PNG と [themes/](themes/) の SVG を Qt リソースとして登録 |
| [example/MainWindow.ui](example/MainWindow.ui) | 各種ウィジェットを配置したサンプル画面 |
