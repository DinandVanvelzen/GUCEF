/*
 *  gucefGUI_TestApp: Application for testing gucefGUI
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_GUI_CTEXTEDITOR_H
#include "gucefGUI_CTextEditor.h"
#define GUCEF_GUI_CTEXTEDITOR_H
#endif /* GUCEF_GUI_CTEXTEDITOR_H ? */

#ifndef GUCEF_GUI_CSECRETINPUT_H
#include "gucefGUI_CSecretInput.h"
#define GUCEF_GUI_CSECRETINPUT_H
#endif /* GUCEF_GUI_CSECRETINPUT_H ? */

#ifndef GUCEF_GUI_CLAYOUTLINT_H
#include "gucefGUI_CLayoutLint.h"
#define GUCEF_GUI_CLAYOUTLINT_H
#endif /* GUCEF_GUI_CLAYOUTLINT_H ? */

#ifndef GUCEF_GUI_CWIDGETPAINTER_H
#include "gucefGUI_CWidgetPainter.h"
#define GUCEF_GUI_CWIDGETPAINTER_H
#endif /* GUCEF_GUI_CWIDGETPAINTER_H ? */

#include "gucefGUI_TestAssetFormSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

using namespace GUITEST;

typedef CORE::CString TString;

/** The glyphs of the test font are 6 pixels wide and 9 high */
const Int32 GlyphWidth = 6;

/** The clipboard of the tests */
TString g_clipboard;

bool
WriteTestClipboard( const char* text )
{
    g_clipboard = GUCEF_NULL != text ? text : "";
    return true;
}

bool
ReadTestClipboard( char* dest, UInt32 size, UInt32* written )
{
    const UInt32 length = (UInt32) g_clipboard.ByteSize() - 1;
    if ( length + 1 > size )
        return false;
    memcpy( dest, g_clipboard.C_String(), length );
    dest[ length ] = '\0';
    *written = length;
    return true;
}

/** Puts the clipboard of the tests in place for as long as it lives */
class CClipboardScope
{
    public:

    CClipboardScope( void )
    {
        g_clipboard.Clear();
        GUI::CSecretInput::SetClipboardReader( &ReadTestClipboard );
        GUI::CSecretInput::SetClipboardWriter( &WriteTestClipboard );
    }

    ~CClipboardScope()
    {
        GUI::CSecretInput::SetClipboardReader( GUCEF_NULL );
        GUI::CSecretInput::SetClipboardWriter( GUCEF_NULL );
    }
};

/**
 *  An editor at (10, 10) whose text rectangle is 'columns' glyphs wide: a frame of 1 and a padding of 4 at each side and
 *  the room of the scroll bar
 */
class CEditorScene
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    GUI::CWidget* screen;
    GUI::CTextEditor* editor;

    CEditorScene( Int32 columns = 10, Int32 rows = 4 )
        : contextPtr( CreateFormContext() ), context( GUCEF_NULL ), screen( GUCEF_NULL ), editor( GUCEF_NULL )
    {
        context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        if ( GUCEF_NULL == context )
            return;
        screen = MakeScreen( context );
        editor = GUI::CWidget::As< GUI::CTextEditor >( context->CreateWidget( "TextEditor", "Notes", screen ) );
        if ( GUCEF_NULL == editor )
            return;
        editor->SetProperty( "Font", "Test" );
        editor->SetProperty( "Position", "0,10 0,10" );
        const Int32 width = columns * GlyphWidth + 10 + (Int32) GUI::CTextEditor::SCROLLBAR_WIDTH;
        const Int32 height = rows * editor->GetLineHeight() + 10;
        editor->SetProperty( "Size", "0," + CORE::Int32ToString( width ) + " 0," + CORE::Int32ToString( height ) );
        context->FlushChanges();
    }

    /** The point in the context of a position of the text: in the middle of the left half of the character there */
    void PointOf( UInt32 line, UInt32 column, Int32& x, Int32& y ) const
    {
        const GUI::CRect text = editor->GetTextRect();
        x = 10 + text.left + (Int32) column * GlyphWidth + 1;
        y = 10 + text.top + (Int32) line * editor->GetLineHeight() + editor->GetLineHeight() / 2 - editor->GetScrollPosition();
    }

    void Type( const TString& text )
    {
        context->InjectText( text );
    }
};

UInt32
CountFills( const GUI::CDrawSurface::TCommandVector& commands, const GUI::CColour& colour )
{
    UInt32 count = 0;
    for ( UInt32 i=0; i<(UInt32) commands.size(); ++i )
        if ( GUI::CDrawSurface::COMMAND_FILLRECT == commands[ i ].type && commands[ i ].colour == colour )
            ++count;
    return count;
}

TString
TextCommands( const GUI::CDrawSurface::TCommandVector& commands )
{
    TString text;
    for ( UInt32 i=0; i<(UInt32) commands.size(); ++i )
        if ( GUI::CDrawSurface::COMMAND_TEXT == commands[ i ].type )
            text += commands[ i ].text + "|";
    return text;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiTextEditorTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.TextEditor" );

    GUCEF_TESTFW_TESTCASE( "TextEditor: a registered draw surface type with its properties; the text is normalized (line ends, tabs, control characters) and counted in code points" )
    try
    {
        GUI::CWidgetTypeRegistry& registry = GUI::CGuiGlobal::Instance()->GetWidgetTypeRegistry();
        ASSERT_TRUE( registry.IsRegistered( "TextEditor" ) && registry.IsA( "TextEditor", "DrawSurface" ) );
        ASSERT_TRUE( GUCEF_NULL != registry.FindProperty( "TextEditor", "EmptyText" ) && GUCEF_NULL != registry.FindProperty( "TextEditor", "WordWrap" ) );
        ASSERT_TRUE( "true" == registry.FindProperty( "TextEditor", "Focusable" )->defaultValue );

        CEditorScene scene;
        ASSERT_TRUE( GUCEF_NULL != scene.editor );
        GUI::CTextEditor* editor = scene.editor;
        ASSERT_TRUE( editor->IsFocusable() && 0 == editor->GetLength() && 1 == editor->GetDisplayLineCount() );
        editor->SetText( "one\r\ntwo\rthree\tfour\x01" );
        ASSERT_TRUE( "one\ntwo\nthree    four" == editor->GetText() && editor->GetText() == editor->GetProperty( "Text" ) );
        ASSERT_TRUE( "a\nb" == GUI::CTextEditor::NormalizeText( "a\r\nb" ) );
        // UTF-8: positions are code points, the bytes are more
        const TString accented = "h\xC3\xA9llo \xE2\x82\xAC";   // "héllo €"
        editor->SetText( accented );
        ASSERT_TRUE( 7 == editor->GetLength() && 7 == accented.Length() && 10 == accented.ByteSize() - 1 );
        // a text set as the property is taken the same way
        editor->SetProperty( "Text", "x\r\ny" );
        ASSERT_TRUE( "x\ny" == editor->GetText() && 0 == editor->GetCaret() && 2 == editor->GetDisplayLineCount() );
        editor->SetProperty( "MaxLength", "2" );
        ASSERT_TRUE( "x\n" == editor->GetText() );
        editor->SetText( "abcdef" );
        ASSERT_TRUE( "ab" == editor->GetText() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TextEditor: typing, Enter, Backspace and Delete edit at the caret, whole code points; a multi-byte character is one step; MaxLength cuts what is typed; ReadOnly refuses edits; events and ValueChangedEvent follow" )
    try
    {
        CEditorScene scene;
        ASSERT_TRUE( GUCEF_NULL != scene.editor );
        GUI::CTextEditor* editor = scene.editor;
        GUI::CGUIContext* context = scene.context;
        CEventRecorder changed( editor, GUI::CTextEditor::TextChangedEvent );
        CEventRecorder valueChanged( editor, GUI::CWidget::ValueChangedEvent );
        CEventRecorder caretMoved( editor, GUI::CTextEditor::CaretMovedEvent );
        ClickWidget( context, editor );
        ASSERT_TRUE( editor->HasFocus() );
        scene.Type( "Hi" );
        PressKey( context, INPUT::KEYCODE_RETURN );
        scene.Type( "\xC3\xA9t\xC3\xA9" );    // "été"
        ASSERT_TRUE( "Hi\n\xC3\xA9t\xC3\xA9" == editor->GetText() && 6 == editor->GetCaret() && 2 == editor->GetDisplayLineCount() );
        ASSERT_TRUE( changed.count >= 3 && valueChanged.count >= 3 && caretMoved.count >= 3 );
        PressKey( context, INPUT::KEYCODE_BACK );
        ASSERT_TRUE( "Hi\n\xC3\xA9t" == editor->GetText() && 5 == editor->GetCaret() );
        PressKey( context, INPUT::KEYCODE_LEFT );
        PressKey( context, INPUT::KEYCODE_LEFT );
        PressKey( context, INPUT::KEYCODE_DELETE );
        ASSERT_TRUE( "Hi\nt" == editor->GetText() && 3 == editor->GetCaret() );
        // a control character typed is left out; Tab and Escape are left to the context
        scene.Type( "\x07" );
        ASSERT_TRUE( "Hi\nt" == editor->GetText() );
        GUI::CWidget* next = context->CreateWidget( "Editbox", "Next", scene.screen );
        next->SetProperty( "Position", "0,10 0,200" );
        next->SetProperty( "Size", "0,100 0,20" );
        context->FlushChanges();
        PressKey( context, INPUT::KEYCODE_TAB );
        ASSERT_TRUE( next->HasFocus() && "Hi\nt" == editor->GetText() );
        context->SetFocus( editor );

        // the most characters
        editor->SetProperty( "MaxLength", "6" );
        editor->SetCaret( editor->GetLength() );
        scene.Type( "uvwxyz" );
        ASSERT_TRUE( "Hi\ntuv" == editor->GetText() && 6 == editor->GetLength() );
        editor->SetProperty( "MaxLength", "0" );

        // read only: the caret moves, the text stays
        editor->SetProperty( "ReadOnly", "true" );
        const UInt32 before = changed.count;
        scene.Type( "q" );
        PressKey( context, INPUT::KEYCODE_BACK );
        PressKey( context, INPUT::KEYCODE_RETURN );
        PressKey( context, INPUT::KEYCODE_HOME );
        ASSERT_TRUE( "Hi\ntuv" == editor->GetText() && before == changed.count && 3 == editor->GetCaret() );
        editor->SetProperty( "ReadOnly", "false" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TextEditor: lines wider than the editor break after the last space that fits, a long word between characters; without WordWrap a line stays whole and the view follows the caret sideways" )
    try
    {
        CEditorScene scene( 10 );
        ASSERT_TRUE( GUCEF_NULL != scene.editor );
        GUI::CTextEditor* editor = scene.editor;
        ASSERT_TRUE( 10 * GlyphWidth == editor->GetTextRect().width );
        editor->SetText( "alpha beta gamma\nabcdefghijklmnop\n\nend" );
        ASSERT_TRUE( 6 == editor->GetDisplayLineCount() );
        ASSERT_TRUE( "alpha beta " == editor->GetDisplayLineText( 0 ) && "gamma" == editor->GetDisplayLineText( 1 ) );
        ASSERT_TRUE( "abcdefghij" == editor->GetDisplayLineText( 2 ) && "klmnop" == editor->GetDisplayLineText( 3 ) );
        ASSERT_TRUE( editor->GetDisplayLineText( 4 ).IsNULLOrEmpty() && "end" == editor->GetDisplayLineText( 5 ) );
        ASSERT_TRUE( editor->GetDisplayLines()[ 0 ].softBreak && !editor->GetDisplayLines()[ 1 ].softBreak );
        // where a line is broken the position is the start of the next line
        ASSERT_TRUE( 1 == editor->GetLineOfIndex( 11 ) && 0 == editor->GetLineOfIndex( 10 ) );
        // a wider editor breaks the lines again
        editor->SetProperty( "Size", "0," + CORE::Int32ToString( 20 * GlyphWidth + 10 + (Int32) GUI::CTextEditor::SCROLLBAR_WIDTH ) + " 0,80" );
        scene.context->FlushChanges();
        ASSERT_TRUE( 4 == editor->GetDisplayLineCount() && "alpha beta gamma" == editor->GetDisplayLineText( 0 ) );

        editor->SetProperty( "WordWrap", "false" );
        editor->SetProperty( "Size", "0," + CORE::Int32ToString( 10 * GlyphWidth + 10 + (Int32) GUI::CTextEditor::SCROLLBAR_WIDTH ) + " 0,80" );
        scene.context->FlushChanges();
        ASSERT_TRUE( 4 == editor->GetDisplayLineCount() && "abcdefghijklmnop" == editor->GetDisplayLineText( 1 ) );
        editor->SetCaret( 16 );
        ASSERT_TRUE( 16 * GlyphWidth + 1 - 10 * GlyphWidth == editor->GetHorizontalScrollPosition() );
        editor->SetCaret( 0 );
        ASSERT_TRUE( 0 == editor->GetHorizontalScrollPosition() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TextEditor: the caret keys: arrows, Ctrl for words, Up and Down keep the column, Home and End of the shown line, Ctrl+Home and Ctrl+End, PageUp and PageDown; Shift selects and an arrow drops the selection at its end" )
    try
    {
        CEditorScene scene( 10, 3 );
        ASSERT_TRUE( GUCEF_NULL != scene.editor );
        GUI::CTextEditor* editor = scene.editor;
        GUI::CGUIContext* context = scene.context;
        context->SetFocus( editor );
        // lines: "alpha beta " "gamma" | "x" | "abcdefghij" "klmnop" | "1" "2" "3" "4" "5"
        editor->SetText( "alpha beta gamma\nx\nabcdefghijklmnop\n1\n2\n3\n4\n5" );
        ASSERT_TRUE( 10 == editor->GetDisplayLineCount() );
        PressKey( context, INPUT::KEYCODE_RIGHT, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( 6 == editor->GetCaret() );
        PressKey( context, INPUT::KEYCODE_RIGHT, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( 11 == editor->GetCaret() );
        PressKey( context, INPUT::KEYCODE_LEFT, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( 6 == editor->GetCaret() );
        // End of a broken line stays before its last character (the next position starts the next line)
        PressKey( context, INPUT::KEYCODE_END );
        ASSERT_TRUE( 10 == editor->GetCaret() && 0 == editor->GetLineOfIndex( editor->GetCaret() ) );
        PressKey( context, INPUT::KEYCODE_HOME );
        ASSERT_TRUE( 0 == editor->GetCaret() );
        // Down keeps the column: column 3 of "alpha" is column 3 of "gamma", of "x" its end, then column 3 of "abcdefghij"
        editor->SetCaret( 3 );
        PressKey( context, INPUT::KEYCODE_DOWN );
        ASSERT_TRUE( 14 == editor->GetCaret() );
        PressKey( context, INPUT::KEYCODE_DOWN );
        ASSERT_TRUE( 18 == editor->GetCaret() );
        PressKey( context, INPUT::KEYCODE_DOWN );
        ASSERT_TRUE( 22 == editor->GetCaret() );
        PressKey( context, INPUT::KEYCODE_UP );
        PressKey( context, INPUT::KEYCODE_UP );
        ASSERT_TRUE( 14 == editor->GetCaret() );
        PressKey( context, INPUT::KEYCODE_UP );
        PressKey( context, INPUT::KEYCODE_UP );
        ASSERT_TRUE( 0 == editor->GetCaret() );
        // Shift selects; an arrow without it drops the selection at its end
        PressKey( context, INPUT::KEYCODE_END, INPUT::KEYMOD_SHIFT );
        ASSERT_TRUE( editor->HasSelection() && "alpha beta" == editor->GetSelectedText() );
        PressKey( context, INPUT::KEYCODE_LEFT );
        ASSERT_TRUE( !editor->HasSelection() && 0 == editor->GetCaret() );
        PressKey( context, INPUT::KEYCODE_END, INPUT::KEYMOD_CTRL | INPUT::KEYMOD_SHIFT );
        ASSERT_TRUE( editor->GetLength() == editor->GetCaret() && editor->GetText() == editor->GetSelectedText() );
        PressKey( context, INPUT::KEYCODE_RIGHT );
        ASSERT_TRUE( !editor->HasSelection() && editor->GetLength() == editor->GetCaret() );
        PressKey( context, INPUT::KEYCODE_HOME, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( 0 == editor->GetCaret() && 0 == editor->GetScrollPosition() );
        // a page is the shown lines but one: 3 lines show, so 2 lines down
        PressKey( context, INPUT::KEYCODE_PGDOWN );
        ASSERT_TRUE( 2 == editor->GetLineOfIndex( editor->GetCaret() ) );
        PressKey( context, INPUT::KEYCODE_PGDOWN );
        PressKey( context, INPUT::KEYCODE_PGDOWN );
        ASSERT_TRUE( 6 == editor->GetLineOfIndex( editor->GetCaret() ) && editor->GetScrollPosition() > 0 );
        PressKey( context, INPUT::KEYCODE_PGUP, INPUT::KEYMOD_SHIFT );
        ASSERT_TRUE( 4 == editor->GetLineOfIndex( editor->GetCaret() ) && editor->HasSelection() );
        // the caret is always in view
        const GUI::CRect caret = editor->GetCaretRect();
        ASSERT_TRUE( caret.top >= editor->GetTextRect().top && caret.Bottom() <= editor->GetTextRect().Bottom() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TextEditor: Ctrl+A, Ctrl+C, Ctrl+X, Ctrl+V and Shift+Insert with the clipboard of CSecretInput, a paste normalized and cut to MaxLength; ReadOnly copies but does not cut or paste; Ctrl+Z undoes typing as one step and Ctrl+Y redoes" )
    try
    {
        CClipboardScope clipboard;
        CEditorScene scene( 20 );
        ASSERT_TRUE( GUCEF_NULL != scene.editor );
        GUI::CTextEditor* editor = scene.editor;
        GUI::CGUIContext* context = scene.context;
        context->SetFocus( editor );
        editor->SetText( "first line\nsecond" );
        PressKey( context, INPUT::KEYCODE_A, INPUT::KEYMOD_CTRL );
        PressKey( context, INPUT::KEYCODE_C, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( "first line\nsecond" == g_clipboard );
        editor->Select( 0, 6 );
        PressKey( context, INPUT::KEYCODE_X, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( "first " == g_clipboard && "line\nsecond" == editor->GetText() && 0 == editor->GetCaret() );
        g_clipboard = "a\r\nb\tc";
        PressKey( context, INPUT::KEYCODE_V, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( "a\nb    cline\nsecond" == editor->GetText() && 8 == editor->GetCaret() );
        g_clipboard = "\xE2\x82\xAC";
        PressKey( context, INPUT::KEYCODE_INSERT, INPUT::KEYMOD_SHIFT );
        ASSERT_TRUE( 9 == editor->GetCaret() && "a\nb    c\xE2\x82\xAC" "line\nsecond" == editor->GetText() );
        // the paste is one undo step, typing is one step until something else happens
        ASSERT_TRUE( editor->CanUndo() && editor->Undo() && "a\nb    cline\nsecond" == editor->GetText() && 8 == editor->GetCaret() );
        ASSERT_TRUE( editor->Redo() && "a\nb    c\xE2\x82\xAC" "line\nsecond" == editor->GetText() );
        editor->SetText( "" );
        scene.Type( "a" );
        scene.Type( "b" );
        scene.Type( "c" );
        PressKey( context, INPUT::KEYCODE_LEFT );
        scene.Type( "X" );
        ASSERT_TRUE( "abXc" == editor->GetText() );
        PressKey( context, INPUT::KEYCODE_Z, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( "abc" == editor->GetText() );
        PressKey( context, INPUT::KEYCODE_Z, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( editor->GetText().IsNULLOrEmpty() && !editor->CanUndo() );
        PressKey( context, INPUT::KEYCODE_Y, INPUT::KEYMOD_CTRL );
        PressKey( context, INPUT::KEYCODE_Z, INPUT::KEYMOD_CTRL | INPUT::KEYMOD_SHIFT );
        ASSERT_TRUE( "abXc" == editor->GetText() );

        // the paste is cut at the most characters
        editor->SetProperty( "MaxLength", "6" );
        g_clipboard = "123456789";
        editor->SetCaret( 4 );
        PressKey( context, INPUT::KEYCODE_V, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( "abXc12" == editor->GetText() );
        editor->SetProperty( "MaxLength", "0" );

        // read only
        editor->SetProperty( "ReadOnly", "true" );
        editor->SelectAll();
        g_clipboard = "zzz";
        PressKey( context, INPUT::KEYCODE_X, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( "abXc12" == editor->GetText() && "zzz" == g_clipboard );
        PressKey( context, INPUT::KEYCODE_V, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( "abXc12" == editor->GetText() );
        PressKey( context, INPUT::KEYCODE_INSERT, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( "abXc12" == g_clipboard );
        ASSERT_FALSE( editor->Undo() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TextEditor: the pointer places the caret, Shift+click and a drag select, a double click selects a word and a triple click its line; the wheel, the thumb and the track scroll; the caret is kept in view when typing at the end" )
    try
    {
        CEditorScene scene( 10, 3 );
        ASSERT_TRUE( GUCEF_NULL != scene.editor );
        GUI::CTextEditor* editor = scene.editor;
        GUI::CGUIContext* context = scene.context;
        editor->SetText( "alpha beta gamma\nsecond line" );
        Int32 x = 0, y = 0;
        scene.PointOf( 0, 2, x, y );
        ClickAt( context, x, y );
        ASSERT_TRUE( editor->HasFocus() && 2 == editor->GetCaret() && !editor->HasSelection() );
        // a click in the right half of a character puts the caret after it
        context->RenderFrame( 1000 );
        scene.PointOf( 0, 2, x, y );
        ClickAt( context, x + GlyphWidth - 2, y );
        ASSERT_TRUE( 3 == editor->GetCaret() );
        scene.PointOf( 1, 3, x, y );
        context->RenderFrame( 1000 );
        context->InjectKey( INPUT::KEYCODE_LSHIFT, true, INPUT::KEYMOD_SHIFT );
        ClickAt( context, x, y );
        context->InjectKey( INPUT::KEYCODE_LSHIFT, false, 0 );
        ASSERT_TRUE( 3 == editor->GetSelectionStart() && 14 == editor->GetSelectionEnd() );
        // a drag from the start of "beta" to the middle of "gamma"
        context->RenderFrame( 1000 );
        scene.PointOf( 0, 6, x, y );
        context->InjectMouseMove( x, y );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        scene.PointOf( 1, 2, x, y );
        context->InjectMouseMove( x, y );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        ASSERT_TRUE( "beta ga" == editor->GetSelectedText() );
        context->RenderFrame( 1000 );
        // a double click on "beta" selects it, a triple click its line (the paragraph)
        scene.PointOf( 0, 7, x, y );
        ClickAt( context, x, y );
        ClickAt( context, x, y );
        ASSERT_TRUE( "beta" == editor->GetSelectedText() );
        ClickAt( context, x, y );
        ASSERT_TRUE( "alpha beta gamma" == editor->GetSelectedText() );
        context->RenderFrame( 1000 );

        // scrolling: twelve lines in a view of three
        TString text;
        for ( UInt32 i=0; i<12; ++i )
            text += ( 0 == i ? TString() : TString( "\n" ) ) + "line " + CORE::UInt32ToString( i );
        editor->SetText( text );
        const Int32 lineHeight = editor->GetLineHeight();
        ASSERT_TRUE( editor->IsScrollable() && 9 * lineHeight == editor->GetMaxScrollPosition() && !editor->GetThumbRect().IsEmpty() );
        scene.PointOf( 1, 2, x, y );
        context->InjectMouseMove( x, y );
        context->InjectMouseWheel( -1 );
        ASSERT_TRUE( 3 * lineHeight == editor->GetScrollPosition() && 3 * lineHeight == editor->GetIntProperty( "ScrollPosition" ) );
        context->InjectMouseWheel( -10 );
        ASSERT_TRUE( editor->GetMaxScrollPosition() == editor->GetScrollPosition() );
        context->InjectMouseWheel( 10 );
        ASSERT_TRUE( 0 == editor->GetScrollPosition() );
        // the track below the thumb pages down, the thumb drags
        const GUI::CRect track = editor->GetTrackRect();
        context->RenderFrame( 1000 );
        ClickAt( context, 10 + track.left + 2, 10 + track.Bottom() - 2 );
        ASSERT_TRUE( 3 * lineHeight == editor->GetScrollPosition() );
        const GUI::CRect thumb = editor->GetThumbRect();
        context->InjectMouseMove( 10 + thumb.left + 2, 10 + thumb.top + 2 );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        context->InjectMouseMove( 10 + thumb.left + 2, 10 + track.Bottom() + 40 );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        ASSERT_TRUE( editor->GetMaxScrollPosition() == editor->GetScrollPosition() );
        // typing at the end keeps the caret in view
        editor->SetScrollPosition( 0 );
        context->SetFocus( editor );
        PressKey( context, INPUT::KEYCODE_END, INPUT::KEYMOD_CTRL );
        PressKey( context, INPUT::KEYCODE_RETURN );
        scene.Type( "more" );
        ASSERT_TRUE( editor->GetMaxScrollPosition() == editor->GetScrollPosition() && 10 * lineHeight == editor->GetScrollPosition() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TextEditor: drawn as a field with a frame (in the focus colour while focused), the shown lines only, the selection behind the text, the caret, the scroll bar and the placeholder while empty" )
    try
    {
        CEditorScene scene( 10, 3 );
        ASSERT_TRUE( GUCEF_NULL != scene.editor );
        GUI::CTextEditor* editor = scene.editor;
        // the text shown while empty is shortened to the width (10 glyphs)
        editor->SetProperty( "EmptyText", "Short\nWhat changed and why" );
        editor->Redraw();
        ASSERT_TRUE( "Short|What ch...|" == TextCommands( editor->GetCommands() ) );
        editor->SetText( "alpha beta gamma\nx\ny\nz\nw" );
        scene.context->SetFocus( editor );
        editor->Select( 6, 13 );
        editor->Redraw();
        const GUI::CDrawSurface::TCommandVector& commands = editor->GetCommands();
        // three lines are shown (the scroll bar is there for the others); the space a line is broken after is not drawn
        ASSERT_TRUE( "alpha beta|gamma|x|" == TextCommands( commands ) );
        ASSERT_TRUE( 2 == CountFills( commands, editor->GetColourProperty( "SelectionColour" ) ) );
        ASSERT_TRUE( 1 == CountFills( commands, editor->GetColourProperty( "ThumbColour" ) ) && 1 == CountFills( commands, editor->GetColourProperty( "TrackColour" ) ) );
        bool focusFrame = false;
        for ( UInt32 i=0; i<(UInt32) commands.size(); ++i )
            if ( GUI::CDrawSurface::COMMAND_STROKERECT == commands[ i ].type && GUI::CColour( 200, 200, 90, 255 ) == commands[ i ].colour )
                focusFrame = true;
        ASSERT_TRUE( focusFrame );
        // the caret: a line of the text colour, one pixel wide
        const GUI::CRect caret = editor->GetCaretRect();
        bool caretDrawn = false;
        for ( UInt32 i=0; i<(UInt32) commands.size(); ++i )
            if ( GUI::CDrawSurface::COMMAND_FILLRECT == commands[ i ].type && 1 == commands[ i ].rect.width && caret.left == commands[ i ].rect.left )
                caretDrawn = true;
        ASSERT_TRUE( caretDrawn );
        // the context draws it as a draw surface
        scene.context->RenderFrame( 16 );
        GUI::CDrawSurface::TCommandVector painted;
        GUI::CWidgetPainter::Paint( *editor, *scene.context, painted );
        ASSERT_TRUE( TextCommands( painted ).HasSubstr( "alpha beta" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TextEditor: an editor filling a dialog has no layout lint findings at 1280 x 720 to 3440 x 1440, with a long text and while it is empty" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        GUI::CGUIContext* context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        ASSERT_TRUE( GUCEF_NULL != context );
        context->RegisterFont( "Lint", MakeLayoutLintFont() );
        GUI::CWidget* screen = MakeScreen( context );
        GUI::CWidget* label = context->CreateWidget( "Label", "NotesLabel", screen );
        label->SetProperty( "Font", "Lint" );
        label->SetProperty( "Text", "Notes" );
        label->SetProperty( "Position", "0,8 0,8" );
        label->SetProperty( "Size", "1,-16 0,26" );
        GUI::CTextEditor* editor = GUI::CWidget::As< GUI::CTextEditor >( context->CreateWidget( "TextEditor", "Notes", screen ) );
        ASSERT_TRUE( GUCEF_NULL != editor );
        editor->SetProperty( "Font", "Lint" );
        editor->SetProperty( "Position", "0,8 0,40" );
        editor->SetProperty( "Size", "1,-16 0,120" );
        editor->SetProperty( "EmptyText", "What changed, on the first line\nWhy, and what to look at, on the lines after it" );
        const UInt32 sizes[ 4 ][ 2 ] = { { 1280, 720 }, { 1920, 1080 }, { 2560, 1440 }, { 3440, 1440 } };
        for ( UInt32 pass=0; pass<2; ++pass )
        {
            TString text;
            for ( UInt32 i=0; 1 == pass && i<40; ++i )
                text += "The notes of a revision, a sentence long enough to wrap at every width. ";
            editor->SetText( text );
            for ( UInt32 s=0; s<4; ++s )
            {
                context->SetLogicalResolution( sizes[ s ][ 0 ], sizes[ s ][ 1 ] );
                context->RenderFrame( 16 );
                context->RenderFrame( 16 );
                GUI::CLayoutLintOptions options;
                options.root = screen;
                GUI::TLayoutLintFindingVector findings;
                GUI::CLayoutLint lint;
                lint.Run( *context, options, findings );
                const UInt32 found = GUI::CLayoutLint::CountAtLeast( findings, GUI::LAYOUTLINTSEVERITY_WARNING );
                if ( 0 != found )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TextEditor lint at " << sizes[ s ][ 0 ] << "x" << sizes[ s ][ 1 ] << ": " << GUI::CLayoutLint::Report( findings, 20 ) );
                ASSERT_TRUE( 0 == found );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
