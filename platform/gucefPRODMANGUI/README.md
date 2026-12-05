# gucefPRODMANGUI

Prebaked gucefGUI forms for the products of a launcher or the self update of an application, on top of gucefPRODMAN. The module depends on gucefGUI and gucefPRODMAN and uses existing gucefGUI widgets only; gucefPRODMAN has no GUI dependency. The design is in `PatcherLauncher_Design.md` (section 5.1 and 5.1.1) of the design documents.

## Classes

| header (`gucefPRODMANGUI_`) | purpose |
|---|---|
| `CProductActionForm.h` | the primary button of one product: Install, Update, Play, Pause, Resume, Retry, Repair, Buy, Launching, Playing and the disabled states, with the progress bar part of the button, an accent colour, a focus ring and the events `ActionInvokedEvent` and `ActionFailedEvent` |
| `CProductActionView.h` | the decision of the button for one `CProductStatus`, without widgets |
| `CProductStatusBarForm.h` | version and channel, download size, progress bar, rate, time left and the sentence of the phase; a full and a compact layout |
| `CProductListForm.h` | the products and their children as a list or a rail, as a tree or flat, with an icon, a name, a badge per state and selection (`SelectionChangedEvent`, `ProductActivatedEvent`) |
| `CUpdateBannerForm.h` | the one line strip for the update of one product: Available (Update now, Later, What's new), Downloading (Pause, Resume), Ready (Restart now), Failed (Retry) |
| `CUpdateQueueModel.h` | a `GUI::CITransferQueueModel` over the product manager for the `CTransferQueueForm` of gucefGUI |
| `CIProductActionSink.h`, `CProductManagerActionSink.h` | where the buttons send the action; the default calls the manager |
| `CProductActionEventData.h` | the data of the action events: product id, action and, for a refusal, the reason |
| `CAccentColour.h` | the accent colour of a product and the colours of a control that has it as its fill, chosen for contrast |
| `CProductTexts.h` | every text of the forms in one table, replaceable by id or by key |
| `CPRODMANGuiGlobal.h` | the module global (registers the events, holds the table of texts) |

## Wiring

```cpp
PRODMANGUI::CPRODMANGuiGlobal::Instance();              // once, as every application using the module does

PRODMANGUI::CProductListForm list( context );
list.Build( railPlaceholder );                          // or Build(): a widget of its own
list.SetStyle( PRODMANGUI::CProductListForm::STYLE_RAIL );
list.SetProductManager( &manager );                     // follows ProductStatusChangedEvent / ProductListChangedEvent

PRODMANGUI::CProductActionForm action( context );
action.Build( buttonPlaceholder );
action.SetProductManager( &manager );
action.SetProductId( "mygame" );
action.SetAccentColourText( artOfTheProduct.GetAccentColour() );   // "#3366CC"

PRODMANGUI::CProductStatusBarForm status( context );
status.Build( statusPlaceholder );
status.SetProductManager( &manager );
status.SetProductId( "mygame" );

PRODMANGUI::CUpdateQueueModel queue;
queue.SetProductManager( &manager );
transferQueueForm.SetModel( &queue );                   // GUI::CTransferQueueForm
```

The list tells which product the player chose (`SelectionChangedEvent`); the shell then calls `SetProductId()` of the action and status forms. A form built in a placeholder fills it; the shell lays the placeholders out.

An application that is not a launcher puts the banner in its window and tells it the version it runs:

```cpp
PRODMANGUI::CUpdateBannerForm banner( context );
banner.Build( stripPlaceholder );
banner.SetProductManager( &manager );
banner.SetProductId( "myapp" );
banner.SetRunningVersion( "1.4.0" );                    // an installed version that differs means: restart to finish the update
// subscribe to WhatsNewRequestedEvent and RestartRequestedEvent: the application decides what they do
```

For the update of the program's own product to be offered with Update now, the manager has to see that product as not running (`CProductManager::SetRunningProbe()` with a probe that says so): a running product has no Update action, and the update of a running program is staged and applied by the helper of the self update.

## Taking part in the actions

`CProductActionForm`, `CUpdateBannerForm` and `CUpdateQueueModel` call a `CIProductActionSink`. Derive from `CProductManagerActionSink` (or from `CIProductActionSink`) to ask for a confirmation, choose the install location, count the click or open a folder, and give it with `SetActionSink()`. `CProductManagerActionSink::OpenFolder()` shows the folder in the file manager of the system (`CORE::ShowPathInFileManager()`). A sink says false with the reason for an action it did not take; the form tells its observers with `ActionFailedEvent`.

## Texts and localisation

No form holds a string: every text is in `CProductTexts` (`CPRODMANGuiGlobal::Instance()->GetTexts()`), each with an id, a stable key and an English default, and `{0}` and `{1}` places that `Format()` fills in. The table hands its English texts to `GUI::CLocalizedStrings` of gucefGUI as the defaults of the language `en`, and the texts are resolved through it: a translation file loaded there (`LoadFolderFromVfs()`, keyed by the keys of the table) or a language switch (`SetLanguage()`) changes every form, which show their texts again on `LanguageChangedEvent`. A copy of the table can still replace a text by id or key (`Set()`, `SetByKey()`). The reasons carried by action events are diagnostics and not shown by the forms; the badge symbols of the rail are ASCII.

## Accessibility

* The text on every button, badge and message has a contrast of at least 4.5 to 1; for any accent colour the text on the fill is the black or white that has more (`CAccentColour`).
* Every action has a keyboard and controller path: buttons and rows are focusable and reached with Tab, the arrows or the spatial navigation of the context; Enter and Accept press; Right and Left open and close a family of the list.
* Keyboard focus is shown by a ring the form draws; it does not depend on the theme or the accent.
* Sizes come from the font of the theme; no form sets a font.
* No state is carried by colour alone: a badge has a word or a symbol, a disabled button says the state and why in its tooltip.

## Threading

Everything is for the thread of the GUI, which is the pulse of the product manager: the events of the manager are delivered there and the forms read `CProductStatus` copies, never the engine.

## Tests

`tests/gucefPRODMANGUI_TestApp` runs headless on the null driver of gucefGUI. The fakes (action sink, clock, content feed) are in `TestPmGuiFixtures.h`; `TestPmGuiRig.h` is a small rig with a real product manager and published releases (a copy of what the tests of gucefPRODMAN use, so the test application does not depend on theirs). Run it with `GUCEF_CONSOLE_LOGGER=none`; `GUCEF_TEST_SHOT_DIR` makes the pixel tests write PNG files for people to look at.
