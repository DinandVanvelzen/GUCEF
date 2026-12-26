/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
 *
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

#ifndef GUCEF_GUI_CGUICONTEXT_H
#define GUCEF_GUI_CGUICONTEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWING_H
#include "gucefVECTORGFX_CDrawing.h"
#define GUCEF_VECTORGFX_CDRAWING_H
#endif /* GUCEF_VECTORGFX_CDRAWING_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGMESHCACHE_H
#include "gucefVECTORGFX_CDrawingMeshCache.h"
#define GUCEF_VECTORGFX_CDRAWINGMESHCACHE_H
#endif /* GUCEF_VECTORGFX_CDRAWINGMESHCACHE_H ? */

#ifndef GUCEF_GUI_CISKIN_H
#include "gucefGUI_CISkin.h"
#define GUCEF_GUI_CISKIN_H
#endif /* GUCEF_GUI_CISKIN_H ? */

#ifndef GUCEF_GUI_CIGUICONTEXT_H
#include "gucefGUI_CIGUIContext.h"
#define GUCEF_GUI_CIGUICONTEXT_H
#endif /* GUCEF_GUI_CIGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CGUIEFFECT_H
#include "gucefGUI_CGuiEffect.h"
#define GUCEF_GUI_CGUIEFFECT_H
#endif /* GUCEF_GUI_CGUIEFFECT_H ? */

#ifndef GUCEF_GUI_CICPUEFFECT_H
#include "gucefGUI_CICpuEffect.h"
#define GUCEF_GUI_CICPUEFFECT_H
#endif /* GUCEF_GUI_CICPUEFFECT_H ? */

#ifndef GUCEF_GUI_CTEXTUREDESCRIPTION_H
#include "gucefGUI_CTextureDescription.h"
#define GUCEF_GUI_CTEXTUREDESCRIPTION_H
#endif /* GUCEF_GUI_CTEXTUREDESCRIPTION_H ? */

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#ifndef GUCEF_GUI_CBITMAPFONT_H
#include "gucefGUI_CBitmapFont.h"
#define GUCEF_GUI_CBITMAPFONT_H
#endif /* GUCEF_GUI_CBITMAPFONT_H ? */

#ifndef GUCEF_GUI_CFONTVARIANT_H
#include "gucefGUI_CFontVariant.h"
#define GUCEF_GUI_CFONTVARIANT_H
#endif /* GUCEF_GUI_CFONTVARIANT_H ? */

#ifndef GUCEF_GUI_CWINDOWCONTEXT_H
#include "gucefGUI_CWindowContext.h"
#define GUCEF_GUI_CWINDOWCONTEXT_H
#endif /* GUCEF_GUI_CWINDOWCONTEXT_H ? */

#ifndef GUCEF_GUI_CTOOLTIPSERVICE_H
#include "gucefGUI_CTooltipService.h"
#define GUCEF_GUI_CTOOLTIPSERVICE_H
#endif /* GUCEF_GUI_CTOOLTIPSERVICE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CGUIDriver;
class CForm;
class COnScreenKeyboardForm;
class CScrollPanel;
class CIDisplayTextTransform;
class CLayoutDebugOverlay;
class CSpriteImageCache;
class CIGuiInputPreview;

/**
 *  The part of a GUI context that is the same for every backend. A driver derives its context from
 *  this class and adds rendering, frame capture and, if it wants, its own text measuring.
 *
 *  It owns the widgets, lays them out (UDim positions and sizes, alignment and the container widgets),
 *  keeps the shown forms in order (the last one on top, modal ones keep the input), turns raw input
 *  into routed widget events (hit testing, hover, press and click, double clicks, keyboard focus,
 *  navigation), holds the named images and fonts, applies the theme, and passes changes to the
 *  driver's widget handlers once per frame.
 *
 *  Input is given in logical pixels with the Inject*() methods (tests, scripts and replays use the
 *  same path), or in window pixels with the ProcessWindow*() methods, which map through the present
 *  rectangle first.
 */
class GUCEF_GUI_PUBLIC_CPP CGUIContext : public CIGUIContext                ,
                                         public CORE::CObservingNotifier
{
    public:

    static const CORE::CEvent FrameStartedEvent;        /**< before a frame is updated and drawn; TCloneableUInt32 with the frame time in milliseconds */
    static const CORE::CEvent FrameRenderedEvent;       /**< after a frame was drawn */
    static const CORE::CEvent FormShownEvent;           /**< TCloneableString: the name of the root widget of the form */
    static const CORE::CEvent FormHiddenEvent;

    static void RegisterEvents( void );

    public:

    struct SImageEntry
    {
        IMAGE::TPixelMapPtr pixels;     /**< RGBA, 8 bits per channel */
        UInt32 revision;                /**< goes up whenever the pixels change */
        UInt32 density;                 /**< pixels per logical pixel in each direction */
        bool premultiplied;             /**< the colour channels are multiplied by alpha already: a driver uses them as they are */
        CString parent;                 /**< for a part of another image (RegisterSubImage()): the alias of that image, else empty */
        CRect subRect;                  /**< for a part of another image: where it is, in pixels of that image */

        SImageEntry( void );
    };
    typedef struct SImageEntry TImageEntry;

    typedef GUCEF::vector< CWidget* > TWidgetVector;

    CGUIContext( CGUIDriver* driver, TWindowContextPtr windowContext );

    virtual ~CGUIContext();

    /*
     *  Widgets and forms
     */

    /** Makes a widget of a registered type, below the given parent (NULL: a root, hidden until shown as a form) */
    CWidget* CreateWidget( const CString& widgetType, const CString& widgetName, CWidget* parent );

    /** CIGUIContext: makes a widget of the given type without a name or parent */
    virtual CWidget* CreateWidget( const CString& widgetType ) GUCEF_VIRTUAL_OVERRIDE;

    /** Destroys the widget and every widget below it */
    virtual void DestroyWidget( CWidget* widget ) GUCEF_VIRTUAL_OVERRIDE;

    /** Makes a form of a type registered with the GUI manager ("Form", "FormEx" or an application type) */
    virtual CForm* CreateForm( const CString& formType ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void DestroyForm( CForm* form ) GUCEF_VIRTUAL_OVERRIDE;

    virtual TStringSet GetAvailableFormTypes( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** The registered widget types the driver has a handler for */
    virtual TStringSet GetAvailableWidgetTypes( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** A backend native layout loader, for layouts that are not gucefGUI layouts; NULL when the driver has none */
    virtual CFormBackend* CreateFormBackend( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void DestroyFormBackend( CFormBackend* formBackend ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CGUIDriver* GetDriver( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual TWidgetSet GetOwnedWidgets( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual TFormSet GetOwnedForms( void ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The context takes a form made elsewhere (GUCEF_NEW, for this context) as one of its own: DestroyForm() deletes it,
     *  and when the context goes it deletes it with its other forms, before any widget. For a form owned by a widget,
     *  which cannot know in which order the context destroys its widgets: the widget destroys the form with
     *  DestroyForm() only while OwnsForm() says so. False for a form of another context
     */
    bool AdoptForm( CForm* form );

    /** Whether the form is one of the forms the context deletes (CreateForm(), AdoptForm()); compares the pointer only */
    bool OwnsForm( const CForm* form ) const;

    TWindowContextPtr GetWindowContext( void ) const;

    /** Every root widget (the roots of the forms), in drawing order: the last is on top */
    const TWidgetVector& GetRootWidgets( void ) const;

    /** Shows a root widget on top of the others; with 'modal' input outside of it is ignored until it is hidden */
    bool ShowRoot( CWidget* root, bool modal );

    bool HideRoot( CWidget* root );

    bool IsModalRoot( const CWidget* root ) const;

    /** Whether the root is shown (one of GetRootWidgets()) */
    bool IsRootShown( const CWidget* root ) const;

    /** The topmost visible modal root, NULL when none */
    CWidget* GetModalRoot( void ) const;

    /** Opens a popup widget (a menu, the list of a combo box) at the given place on top of everything; it closes on a click outside */
    bool ShowPopup( CWidget* popup, Int32 x, Int32 y );

    bool ClosePopup( void );

    CWidget* GetPopup( void ) const;

    /*
     *  Images and fonts
     */

    /** Makes pixels available under a name; widgets refer to images by these names. RGBA pixels are expected; other formats are converted */
    bool RegisterImage( const CString& alias, const IMAGE::TPixelMapPtr& pixels );

    /**
     *  As RegisterImage() for a picture with 'density' pixels per logical pixel in each direction: one that
     *  was made for a render scale (see SetRenderScale()). Its logical size is its size in pixels divided by
     *  the density and source rectangles of it (SubRect, CDrawSurface::DrawImage()) are in logical pixels.
     */
    bool RegisterImage( const CString& alias, const IMAGE::TPixelMapPtr& pixels, UInt32 density );

    /**
     *  As RegisterImage() for pixels that are premultiplied already (the colour channels multiplied by alpha, which is what
     *  the vector renderer of gucefVECTORGFX makes): drivers then use them as they are, without a conversion copy. The pixels
     *  must be RGBA with 8 bits per channel: they are not converted.
     */
    bool RegisterImage( const CString& alias, const IMAGE::TPixelMapPtr& pixels, UInt32 density, bool premultiplied );

    /**
     *  Makes 'alias' a part of another registered image, in pixels of that image: an atlas that holds the states of a button, say.
     *  The part shares the texture of the image it is part of, so drawing any of them binds one texture. It has the density of that
     *  image and is drawn like any image, by its alias. The parent must be an image of its own (not a part itself); registering it
     *  again keeps its parts, unregistering it removes them. False for a region that is not inside the parent.
     */
    bool RegisterSubImage( const CString& alias, const CString& parentAlias, const CRect& pixelRect );

    /**
     *  Where the pixels of an alias are: for a part of another image the alias of that image and the rectangle in pixels of it, for
     *  an image of its own the alias itself and an empty rectangle (all of it). False when the alias is not registered
     */
    bool GetImageSource( const CString& alias, CString& baseAlias, CRect& pixelRect ) const;

    /** Whether the pixels of an image are premultiplied (RegisterImage() with the flag); false for images that are not registered */
    bool IsImagePremultiplied( const CString& alias ) const;

    /** The density of an image, 1 for images that are not registered */
    UInt32 GetImageDensity( const CString& alias ) const;

    /** The size of an image in logical pixels; false when the reference does not resolve */
    bool GetImageLogicalSize( const CString& reference, Int32& width, Int32& height );

    /** Tells the context and the driver that the pixels of a registered image changed */
    bool UpdateImage( const CString& alias );

    /*
     *  Vector drawings and skins
     */

    /**
     *  Registers a vector drawing under a name. The drawing stays a drawing: COMMAND_VECTOR commands that name it are drawn from meshes the
     *  context makes of it at the real pixel size (GetVectorMesh()), never from pictures. Registering a name again replaces the drawing and
     *  makes every mesh of the old one invalid. The context keeps the drawing alive. A drawing that only the commands of the
     *  caller name is 'isPrivate': the other widgets are not drawn again for it. The caller gives such a drawing a new name when it changes
     */
    bool RegisterVectorDrawing( const CString& name, const VECTORGFX::TDrawingNoLockPtr& drawing, bool isPrivate = false );

    /** Reads a .gupvgfx drawing from a VFS path and registers it */
    bool LoadVectorDrawing( const CString& name, const CString& vfsPath );

    bool UnregisterVectorDrawing( const CString& name, bool isPrivate = false );

    bool HasVectorDrawing( const CString& name ) const;

    /** The registered drawing; an empty pointer when there is none */
    VECTORGFX::TDrawingNoLockPtr GetVectorDrawing( const CString& name ) const;

    /**
     *  The mesh of a drawing for a rectangle of 'width' x 'height' logical pixels, at the render scale of the context: vertices are in pixels of
     *  the frame from the top left of the rectangle, in straight RGBA. 'parameters' are 'name=value' pairs joined with ';'. Meshes are kept and
     *  handed out again for the same drawing, size, scale and parameters. An empty pointer for a drawing that is not registered or cannot be drawn
     */
    VECTORGFX::TTessellatedMeshNoLockPtr GetVectorMesh( const CString& drawing, const CString& parameters, CDrawSurface::EVectorFit fit, Int32 width, Int32 height );

    /** The memory the kept meshes may take, in bytes (4 MB unless set); a widget that shows many drawings asks for more */
    void SetVectorMeshBudget( UInt32 maxBytes );

    UInt32 GetVectorMeshBudget( void ) const;

    /** Goes up every time a registered vector drawing is replaced or removed, private ones not counted */
    UInt32 GetVectorRevision( void ) const;

    /** Registers a skin under a name (see CISkin); a name that exists is replaced. The skin is shared */
    bool RegisterSkin( const CString& name, const TSkinNoLockPtr& skin );

    bool UnregisterSkin( const CString& name );

    /** The skin of the name: one that was registered, else one the theme defines with a 'Skin' node; NULL when there is none. Good until the next SetTheme() or RegisterSkin() */
    const CISkin* FindSkin( const CString& name ) const;

    /**
     *  As UpdateImage() for a part of the image only, in pixels of the image: drivers that can upload a rectangle of a
     *  texture upload that part (OnImageRegionChanged()), others treat it as a change of the whole image. A web page that
     *  moves its caret changes a few hundred bytes of a frame of megabytes. False for an alias that is not registered
     *  or a region outside the image
     */
    bool UpdateImageRegion( const CString& alias, const CRect& region );

    bool UnregisterImage( const CString& alias );

    bool HasImage( const CString& alias ) const;

    /*
     *  Textures and GPU effects
     */

    /** A texture for effects: what it is, its faces (1, or 6 for a cube), and a revision that goes up whenever it changes */
    class GUCEF_GUI_PUBLIC_CPP CTextureEntry
    {
        public:

        typedef GUCEF::vector< IMAGE::TPixelMapPtr > TPixelMapVector;

        CTextureEntry( void );

        void SetDescription( const CTextureDescription& description );

        const CTextureDescription& GetDescription( void ) const;

        /** RGBA, 8 bits per channel, level after level; the faces of a cube are square and of one size */
        void SetFaces( const TPixelMapVector& faces );

        const TPixelMapVector& GetFaces( void ) const;

        void SetRevision( UInt32 revision );

        UInt32 GetRevision( void ) const;

        private:

        CTextureDescription m_description;
        TPixelMapVector m_faces;
        UInt32 m_revision;
    };

    /**
     *  Makes a texture available to effects under a name (CEffectParameters::GetTextures()): 'faces' holds one picture for a 2D texture
     *  and the 6 square faces of one size for a cube (+X, -X, +Y, -Y, +Z, -Z). With more than one level of detail
     *  (CTextureDescription::GetLevels()) the pictures of each level follow those of the one before, each level half the size of the one
     *  before (at least 1): a caller makes its own smaller levels when the averages of the driver would not do, as for values spread
     *  over two channels. Pictures in other formats are converted to RGBA with 8 bits per channel. Registering a name again replaces
     *  the texture. Textures are not images: CDrawSurface::DrawImage()
     *  does not draw them
     */
    bool RegisterTexture( const CString& alias, const CTextureDescription& description, const GUCEF::vector< IMAGE::TPixelMapPtr >& faces );

    /** Tells the context and the driver that the pixels of the faces of a texture changed */
    bool UpdateTexture( const CString& alias );

    bool UnregisterTexture( const CString& alias );

    bool HasTexture( const CString& alias ) const;

    /** The texture of the name, NULL when there is none. Good until it is registered again or unregistered */
    const CTextureEntry* GetTexture( const CString& alias ) const;

    /**
     *  Registers a GPU effect (see CGuiEffect) under its name; a name that exists is replaced. 'cpuEffect' is the optional CPU version
     *  that drivers without a GPU use; the context does not own it, it must live until the effect is unregistered or replaced. False
     *  for an effect that is not valid
     */
    bool RegisterEffect( const CGuiEffect& effect, CICpuEffect* cpuEffect = GUCEF_NULL );

    bool UnregisterEffect( const CString& name );

    /** The registered effect, NULL when there is none. Good until it is registered again or unregistered */
    const CGuiEffect* GetEffect( const CString& name ) const;

    /** The CPU version of a registered effect, NULL when it has none */
    CICpuEffect* GetCpuEffect( const CString& name ) const;

    /** Goes up every time the effect of the name is registered again; 0 when it is not registered */
    UInt32 GetEffectRevision( const CString& name ) const;

    /**
     *  Goes up every time which effects can be drawn may have changed: one registered or removed, effects switched on or off,
     *  one that failed. A driver that left an effect out compares it to know when to try again
     */
    UInt32 GetEffectsRevision( void ) const;

    /**
     *  Whether CDrawSurface::DrawEffect() draws the effect of the name now: it is registered, effects are enabled, it did not fail
     *  and the driver draws effects on its GPU or, for a driver that draws on the CPU, the effect has a CPU version. When it is false
     *  the caller draws another way, for example on the CPU into an image
     */
    bool IsEffectAvailable( const CString& name ) const;

    /**
     *  Switches GPU effects on or off for this context (on by default): off makes IsEffectAvailable() false for every effect on a
     *  driver with a GPU, which is how an application offers drawing on the CPU as a choice
     */
    void SetEffectsEnabled( bool enabled );

    bool GetEffectsEnabled( void ) const;

    /** Whether the driver of this context draws effects on a GPU (SetGpuEffectsSupported()) */
    bool AreGpuEffectsSupported( void ) const;

    /** Why effects are or are not drawn on the GPU here, for logs: what the driver said and the effects that failed */
    CString GetEffectSupportNote( void ) const;

    /**
     *  For drivers: an effect could not be made (its program did not compile, a texture is missing): it is no longer available
     *  until it is registered again. 'reason' is logged
     */
    void ReportEffectFailure( const CString& name, const CString& reason );

    /** For drivers: whether this context draws effects on a GPU, with a note for the log on why (not) */
    void SetGpuEffectsSupported( bool supported, const CString& note );

    /**
     *  The pixels for an image reference: a registered alias, else a file in the VFS (loaded with the
     *  gucefIMAGE codecs and remembered under its path)
     */
    bool ResolveImage( const CString& reference, IMAGE::TPixelMapPtr& pixels, UInt32& revision );

    /**
     *  The pages of the animated sprites of this context (CSpriteImage) and their memory budget: 96 MB unless
     *  SetBudgetInBytes() of it says otherwise
     */
    CSpriteImageCache& GetSpriteImages( void );

    /** A name that is not used for an image yet, for images widgets register for themselves */
    CString MakeUniqueImageAlias( const CString& prefix );

    bool RegisterFont( const CString& name, const TBitmapFontPtr& font );

    /**
     *  Rasterizes an outline font (TrueType, OpenType: a VFS path) at a pixel size, Latin-1, with the font
     *  rasterizers of the loaded plugins and registers it; false when no rasterizer reads it
     */
    bool RegisterFont( const CString& name, const CString& fontPath, UInt32 pixelSize );

    bool UnregisterFont( const CString& name );

    /**
     *  Registers a font file under a name: an outline font (TrueType, OpenType: a VFS path). Unlike a font
     *  registered as a bitmap font it has no size: the context rasterizes it at the size a widget asks for (its FontSize
     *  property, or GetBitmapFont( name, pixelSize )) times the render scale and keeps the result for the next time
     *  (DefaultFontFileSize for a widget that asks for none). A name that is registered both as a bitmap font and as a
     *  file is the bitmap font. False for an empty name or path.
     */
    bool RegisterFontFile( const CString& name, const CString& path );

    bool UnregisterFontFile( const CString& name );

    bool HasFontFile( const CString& name ) const;

    /**
     *  The bitmap font of a name: a registered one, else the variant that a name of the form "Family|s=24|st=bold" asks
     *  for (see CFontVariant). A variant is made from the font that is registered under its family: a font file at the size of
     *  the variant, a bitmap font as it is. Bold and italic use the family registered as "<Family> Bold", "<Family> Italic"
     *  and "<Family> Bold Italic" when there is one, else the regular face; the letter
     *  spacing of the variant is added to the spacing of the font. A variant is made once and kept until a font is
     *  registered or unregistered or the render scale changes. NULL when the family is not registered.
     */
    TBitmapFontPtr GetBitmapFont( const CString& name ) const;

    /** The bitmap font of a registered family at a size in logical pixels per em (see RegisterFontFile()); a font that is no file is returned as it is */
    TBitmapFontPtr GetBitmapFont( const CString& name, UInt32 pixelSize ) const;

    /** The size a font file is rasterized at for a widget that asks for no size, in logical pixels */
    static const UInt32 DefaultFontFileSize = 16;

    /**
     *  The height of a line of text in a font: the bitmap font's line height, else what MeasureText() says, else 16; times the
     *  line spacing of the display text transform when there is one
     */
    Int32 GetLineHeight( const CString& fontName );

    /**
     *  The least height a single line of text in the font is laid out with and checked against: the line height less an eighth
     *  of it, the leading above the ascenders that a line may lose without losing a glyph (a 25 px line in 22 px)
     */
    Int32 GetMinimumLineHeight( const CString& fontName );

    /** The size of text in a font; the default handles the registered bitmap fonts, a driver adds its own fonts */
    virtual bool MeasureText( const CString& fontName, const CString& text, Int32 maxWidth, Int32& width, Int32& height );

    /**
     *  A transform of the text the painters draw (pseudo-localisation, CPseudoLocalizer): what the widgets hold, the models
     *  and the events are not changed, only what is shown. Not owned: the caller keeps it alive while it is set, NULL removes it
     */
    void SetDisplayTextTransform( CIDisplayTextTransform* transform );

    CIDisplayTextTransform* GetDisplayTextTransform( void ) const;

    /** The text as the painters show it: the display text transform applied, the text itself without one */
    CString GetDisplayText( const CString& text );

    /*
     *  Theme
     */

    /**
     *  Sets the theme: a DataNode "GUITheme" with "Style" children. A style has optional "type", "class",
     *  "name" and "state" attributes (state: hover, pressed, focused, disabled, checked; several joined with ',')
     *  and "Property" children with "name" and "value". The most specific matching style wins
     *  (name before class before type, more states before fewer). Visible, Enabled and Checked are the
     *  state styles select on and are never taken from the theme.
     *
     *  The tree is read once, when it is set: every style is kept with the readings of its attributes and
     *  the styles are indexed by the id of the standard properties they set (by name for any other), so
     *  looking up a value takes only the styles that set the property and compares no property names.
     */
    bool SetTheme( const CORE::CDataNode& theme );

    const CORE::CDataNode& GetTheme( void ) const;

    /** The value the theme gives the property of the widget in its current state */
    bool GetThemeProperty( const CWidget& widget, EWidgetProperty property, CString& value ) const;
    bool GetThemeProperty( const CWidget& widget, const CString& name, CString& value ) const;

    /**
     *  The same without a copy: NULL when the theme gives no value. The value (which remembers what it was read as)
     *  is good until the next SetTheme().
     */
    const CWidgetPropertyValue* FindThemeValue( const CWidget& widget, EWidgetProperty property ) const;
    const CWidgetPropertyValue* FindThemeValue( const CWidget& widget, const CString& name ) const;

    /*
     *  Presentation
     */

    /** The size of the picture everything is laid out in; 0 x 0 means the size of the window */
    void SetLogicalResolution( UInt32 width, UInt32 height );

    UInt32 GetLogicalWidth( void ) const;

    UInt32 GetLogicalHeight( void ) const;

    void SetPresentMode( TPresentMode mode );

    TPresentMode GetPresentMode( void ) const;

    /**
     *  How many pixels a logical pixel has in each direction when the context draws: the frame is the logical
     *  resolution times the scale, layout and drawing stay in logical pixels. Images and fonts with that
     *  density (pictures made for the scale, upscaled art) are drawn pixel for pixel, others are scaled up.
     *  1 by default.
     */
    void SetRenderScale( UInt32 scale );

    UInt32 GetRenderScale( void ) const;

    /** The size of the frame: the logical resolution times the render scale */
    UInt32 GetRenderWidth( void ) const;

    UInt32 GetRenderHeight( void ) const;

    typedef GUCEF::map< CString, CString > TPresentFilterParameters;
    typedef GUCEF::vector< CString > TPresentFilterNames;

    /**
     *  The present filters the driver offers for this context: upscalers that work on the logical picture as it
     *  is presented in the window (drivers with them report the capability "PresentFilters"). None by default.
     */
    virtual TPresentFilterNames GetAvailablePresentFilters( void ) const;

    /** Picks the present filter, empty for none; false (and nothing changes) when the driver does not offer it */
    bool SetPresentFilter( const CString& filterName, const TPresentFilterParameters& parameters );

    const CString& GetPresentFilter( void ) const;

    const TPresentFilterParameters& GetPresentFilterParameters( void ) const;

    /** Where the logical picture lands in the window */
    CRect GetPresentRect( void ) const;

    /** Window pixels to logical pixels; false when the point is outside the picture */
    bool WindowToLogical( Int32 windowX, Int32 windowY, Int32& x, Int32& y ) const;

    /** A picture drawn at the pointer instead of the system cursor (hidden over the window); an empty alias goes back to the system cursor */
    void SetCursor( const CString& imageAlias, Int32 hotspotX, Int32 hotspotY );

    void SetCursorVisible( bool visible );

    /** False while the pointer of the window is over the part of the window that the picture does not cover (the bars around it); true by default */
    bool IsPointerInsidePicture( void ) const;

    bool IsCursorVisible( void ) const;

    const CString& GetCursorImage( void ) const;

    /**
     *  The shape of the pointer of the system while this context is the layer that takes the pointer (and draws no picture
     *  of its own): the window is asked for it when the pointer changes layer or the shape changes, see
     *  CWindowContext::SetSystemCursorShape(). An arrow by default
     */
    void SetSystemCursorShape( TCursorShape shape );

    /** The shape that is shown: the override while there is one (SetSystemCursorShapeOverride()), else the shape that was set */
    TCursorShape GetSystemCursorShape( void ) const;

    /**
     *  A shape that takes the place of the one the layer sets (a driver sets it from what is under the pointer, every frame) until it is
     *  cleared: the busy cursor of CActivityService. The shape that is set goes on underneath and is shown again after
     */
    void SetSystemCursorShapeOverride( TCursorShape shape );

    void ClearSystemCursorShapeOverride( void );

    bool IsSystemCursorShapeOverridden( void ) const;

    Int32 GetCursorHotspotX( void ) const;

    Int32 GetCursorHotspotY( void ) const;

    /** Where the pointer is, in logical pixels */
    Int32 GetPointerX( void ) const;

    Int32 GetPointerY( void ) const;

    /*
     *  Input
     */

    void InjectMouseMove( Int32 x, Int32 y );

    void InjectMouseButton( TMouseButton button, bool down );

    void InjectMouseWheel( Int32 delta );

    /**
     *  Ends the press of the widget that holds the pointer without a release (the window lost the focus, the input was
     *  cancelled): the widget gets MouseCaptureLostEvent. Done by the context itself when that widget is hidden or disabled
     *  or when a layer above takes the input. The reason (optional) is what the user action log says.
     */
    void CancelPointerCapture( const char* reason = GUCEF_NULL );

    void InjectKey( INPUT::KeyCode keyCode, bool down, UInt32 modifiers );

    /** UTF-8 text typed by the user */
    void InjectText( const CString& text );

    void InjectNavigation( TNavigation direction );

    /** Goes up with every button press, wheel turn, key press and text the user gave: a change says the user is at work */
    UInt32 GetUserInputSerial( void ) const { return m_userInputSerial; }

    /** Whether any pointer button is currently pressed */
    bool IsAnyMouseButtonDown( void ) const { return 0 != m_buttonStates; }

    /** Registers a preview listener invoked before widgets receive injected input (not owned) */
    void AddInputPreview( CIGuiInputPreview* preview );

    /** Removes a previously registered preview listener */
    void RemoveInputPreview( CIGuiInputPreview* preview );

    void ProcessWindowMouseMove( Int32 windowX, Int32 windowY );

    /** The topmost widget at a point that takes input (visible, not input transparent), respecting modal roots and the popup */
    CWidget* HitTest( Int32 x, Int32 y ) const;

    CWidget* GetFocus( void ) const;

    bool SetFocus( CWidget* widget );

    typedef GUCEF::vector< TSoftKeyboardKind > TSoftKeyboardKindVector;

    /**
     *  Shows an on-screen keyboard: the first kind of the preference (SetSoftKeyboardPreference()) that is available.
     *  Whether a hardware keyboard is attached does not matter here: this is for an application that binds it to a key or
     *  a button, which someone has set up on purpose. The keys of the built in keyboard go to the widget that has the focus
     *  through the input of the GUI (CGUIInputAdapter), as those of a hardware keyboard do.
     *  @return false when no kind of the preference is available
     */
    bool ShowSoftKeyboard( void );

    /** Hides the on-screen keyboards of this context; true when there was one to hide */
    bool HideSoftKeyboard( void );

    /**
     *  The kinds of on-screen keyboard to use, the first that is available wins. Builtin, then platform by default: the
     *  keyboard of gucefGUI is themed and the same everywhere, the one of the operating system is a fallback. An
     *  application sets it from its configuration, as it differs per platform (a handheld may want only the built in one).
     */
    void SetSoftKeyboardPreference( const TSoftKeyboardKindVector& preference );

    const TSoftKeyboardKindVector& GetSoftKeyboardPreference( void ) const;

    /** Same from a list of names separated by ';', "Builtin;Platform"; false (and nothing changes) when a name is unknown or the list is empty */
    bool SetSoftKeyboardPreference( const CString& preference );

    CString GetSoftKeyboardPreferenceAsString( void ) const;

    /** The built in keyboard once it has been made (by the first ShowSoftKeyboard() that used it), for setting its layout and height; NULL before */
    COnScreenKeyboardForm* GetBuiltinSoftKeyboard( void ) const;

    /**
     *  Whether the on-screen keyboard shows by itself when the focus goes to a widget that is not read only
     *  (CWidget::IsReadOnly()) and hides when it goes to one that is. SOFTKEYBOARDFOLLOW_AUTO by default: only in a window
     *  of a device that is meant to be used without a keyboard, so a desktop never shows one unasked.
     */
    void SetSoftKeyboardFollowMode( TSoftKeyboardFollowMode mode );

    TSoftKeyboardFollowMode GetSoftKeyboardFollowMode( void ) const;

    /**
     *  Whether the on-screen keyboard that follows the focus shows while a hardware keyboard is attached
     *  (INPUT::CInputController::HasHardwareKeyboard()). Off by default: a text keyboard is there to type with.
     *  ShowSoftKeyboard() is not held back by it.
     */
    void SetSoftKeyboardWithHardwareKeyboard( bool show );

    bool GetSoftKeyboardWithHardwareKeyboard( void ) const;

    CWidget* GetHovered( void ) const;

    /** How long the pointer has been on the widget it is on now, in context time */
    UInt64 GetHoverDurationInMs( void ) const;

    /**
     *  The tooltips of this context: on or off, the delay before one shows (1000 ms by default), the maximum width, the colours,
     *  the help source of the briefs of help topics. The context tells it about the pointer, the buttons, the wheel and the keys;
     *  CWidgetPainter::PaintOverlay() draws what it says
     */
    CTooltipService& GetTooltipService( void );
    const CTooltipService& GetTooltipService( void ) const;

    /** Moves the focus like the navigation keys do; false when there is nowhere to go */
    bool Navigate( TNavigation direction );

    /*
     *  Frames
     */

    /** Milliseconds the context has run, the sum of the frame times */
    UInt64 GetTimeInMs( void ) const;

    /** Updates (animations, video, caret), lays out, passes changes to the handlers, then draws; for a frame of the given duration */
    void RenderFrame( UInt32 deltaInMs );

    /** Lays out and passes changes to the handlers without drawing */
    void FlushChanges( void );

    /** Asks for a new layout pass at the next flush */
    void InvalidateLayout( void );

    /** Goes up with every layout pass, so a checker of the layout (the layout debug overlay) knows when to look again */
    UInt32 GetLayoutRevision( void ) const;

    /**
     *  The factors the layout multiplies the pixel lengths of a widget by (positions, sizes, padding, spacing, slot padding, the size of
     *  text with a FontSize): the product of the content scales (CWidget::GetContentScale()) of the widgets above it, the scaled canvases
     *  and scale boxes. 1 and 1 for a widget that is not below any.
     */
    void GetLayoutScale( const CWidget& widget, Float32& scaleX, Float32& scaleY ) const;

    /**
     *  The layout debug overlay of the context (CLayoutDebugOverlay): off unless switched on with its SetMode(), a developer
     *  console command or the environment variable GUCEF_GUI_LAYOUT_LINT ("overlay", "log" or "overlay,log") when the
     *  context is made. CWidgetPainter::PaintOverlay() draws it
     */
    CLayoutDebugOverlay& GetLayoutDebugOverlay( void );

    /** The last frame as RGBA pixels at the render size (the logical resolution times the render scale); false when the driver cannot */
    virtual bool CaptureFrame( IMAGE::TPixelMapPtr& pixels );

    /**
     *  The picture of the window as the last frame left it, RGBA pixels at the size of the window: what the present
     *  pass made of the logical picture (scaled, filtered, other layers). False when the driver cannot
     */
    virtual bool CapturePresentedFrame( IMAGE::TPixelMapPtr& pixels );

    /*
     *  Layers: several contexts can draw in one window. The lowest layer is drawn first and fills the window, the
     *  layers above are drawn over it with their transparency (each at its own logical resolution). Input goes to
     *  the highest layer that shows something (has a visible root); the layers below get none while it does.
     */

    /** The layer of the context in its window; contexts with the same number keep the order they were made in */
    void SetLayer( Int32 layer );

    Int32 GetLayer( void ) const;

    /** Whether the context is the lowest layer of its window (also without a window) */
    bool IsBottomLayer( void ) const;

    /** Whether a root is shown */
    bool HasVisibleRoots( void ) const;

    /**
     *  Whether this layer takes the pointer (moves, buttons, wheel) away from the layers below it, and the shape and picture of
     *  the pointer are its. The layers below get no pointer input while a layer above takes it. A context shows something when
     *  it has a visible root, which is what this answers unless a driver context overrides it (a layer of an immediate mode GUI
     *  takes the pointer only where one of its windows is)
     */
    virtual bool IsTakingPointerInput( void ) const;

    /** As IsTakingPointerInput() for the keyboard (keys and text); a context that is set to pass the keyboard on (SetKeyboardInputPassThrough()) takes none */
    virtual bool IsTakingKeyboardInput( void ) const;

    /**
     *  A layer that passes the keyboard on takes none of it away from the layers below, also while it shows something: a
     *  layer with an on screen keyboard has the keys go to the focus of the application below. False by default
     */
    void SetKeyboardInputPassThrough( bool passThrough );

    bool IsKeyboardInputPassThrough( void ) const;

    /**
     *  A layer that passes the pointer on lets lower layers keep taking pointer input and drawing their cursor, while
     *  its own widgets remain interactive where they sit. False by default
     */
    void SetPointerInputPassThrough( bool passThrough );

    bool IsPointerInputPassThrough( void ) const;

    /**
     *  Whether pointer events coming from the platform input adapter are forwarded into this context. True by default
     */
    void SetPointerInputFromAdapterEnabled( bool enabled );

    bool IsPointerInputFromAdapterEnabled( void ) const;

    /** Whether a higher layer with pointer pass-through is currently hovering, pressing, or showing a popup at the pointer */
    bool HasHigherLayerHandlingPointerAtCursor( void ) const;

    /** Whether a higher layer of the window takes the pointer */
    bool HasHigherLayerTakingPointerInput( void ) const;

    /** Whether a higher layer of the window takes the keyboard */
    bool HasHigherLayerTakingKeyboardInput( void ) const;

    /** Whether a higher layer of the window takes the pointer or the keyboard */
    bool HasHigherLayerTakingInput( void ) const;

    /** Draws a frame of every layer of the window from the bottom up, or of this context when it has no window */
    void RenderWindowLayers( UInt32 deltaInMs );

    protected:

    /** The driver draws the context */
    virtual void OnRender( void );

    /*
     *  Previews: a driver context sees every input event before the widgets do (what comes from tests, scripts and
     *  replays through the Inject*() calls as well as what the input adapter passes on). They are called at the start
     *  of the Inject*() call; true says the event is consumed and the widgets do not get it. InjectNavigation() is not
     *  previewed, the context makes it itself. The context keeps its own state of the pointer whatever a preview says: the
     *  position and the buttons held are recorded, a consumed move takes the hover from the widgets, and a press of a widget
     *  that is in progress still gets its moves and its release. By default nothing is consumed
     */
    virtual bool PreviewMouseMove( Int32 x, Int32 y );
    virtual bool PreviewMouseButton( TMouseButton button, bool down );
    virtual bool PreviewMouseWheel( Int32 delta );
    virtual bool PreviewKey( INPUT::KeyCode keyCode, bool down, UInt32 modifiers );
    virtual bool PreviewText( const CString& text );

    /** Destroys every form and widget; a driver context calls it in its destructor while its backend still exists */
    void DestroyAllWidgets( void );

    /** The order of the roots changed (shown, hidden, brought to front) */
    virtual void OnRootOrderChanged( void );

    /** A registered image was added or changed or removed */
    virtual void OnImageChanged( const CString& alias );

    /** A part of a registered image changed (UpdateImageRegion()), in pixels of the image; by default OnImageChanged() */
    virtual void OnImageRegionChanged( const CString& alias, const CRect& region );

    /** A texture for effects was added or changed or removed */
    virtual void OnTextureChanged( const CString& alias );

    /** An effect was registered, replaced or removed */
    virtual void OnEffectChanged( const CString& name );

    /** The driver's handler for a widget type, the type chain is searched by the context */
    virtual CWidgetHandler* GetWidgetHandler( const CString& widgetType );

    virtual CGUIContext* AsGUIContext( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    friend class CWidget;

    typedef CORE::CTEventHandlerFunctor< CGUIContext > TEventCallback;

    /** The window context wants the layers drawn */
    void OnWindowRedraw( CORE::CNotifier* notifier    ,
                         const CORE::CEvent& eventId  ,
                         CORE::CICloneable* eventData );

    /** The window context changed size */
    void OnWindowSize( CORE::CNotifier* notifier    ,
                       const CORE::CEvent& eventId  ,
                       CORE::CICloneable* eventData );

    /** The window was activated or deactivated */
    void OnWindowActivate( CORE::CNotifier* notifier    ,
                           const CORE::CEvent& eventId  ,
                           CORE::CICloneable* eventData );

    void OnWidgetDirty( CWidget* widget );
    void OnWidgetDestroyed( CWidget* widget );
    void OnWidgetParentChanged( CWidget* widget, CWidget* oldParent );
    void OnWidgetVisibilityChanged( CWidget* widget );
    void UpdateLayout( void );
    void FlushLayoutIfNeeded( void );
    void ResolveSize( const CWidget& widget, const CRect& area, Int32& width, Int32& height ) const;

    /** The rectangle a widget gets in 'area' from its Position, Size and alignment, as PlaceWidget() computes it when the size does not come from the area */
    CRect ResolvePlacedRect( const CWidget& widget, const CRect& area ) const;

    /** Places a child in 'area' by its slot (CLayoutSlot); 'defaultAlign' is the alignment (a CLayoutSlot::EAlign) of an axis the child has no slot alignment for */
    void PlaceSlotChild( CWidget& child, const CRect& area, UInt32 defaultAlign );

    /** HBox and VBox: the children in a row or a column with fill weights, slot padding and slot alignment */
    void LayoutBox( CWidget& widget, const CRect& content, bool horizontal );

    /** Grid: the children in rows of equal columns, each in its cell by its slot */
    void LayoutGrid( CWidget& widget, const CRect& content );

    /** ScaleBox: measures the content at its design size, sets the factors of the box and places the content */
    void LayoutScaleBox( CWidget& widget );

    /** Moves and scales the rectangles of a widget and everything below it for its RenderTransform and RenderPivot */
    void ApplyRenderTransform( CWidget& widget );
    void TransformSubtree( CWidget& widget, Float32 pivotX, Float32 pivotY, Float32 scaleX, Float32 scaleY, Float32 translateX, Float32 translateY );
    static bool IsSingleLineTextWidget( const CWidget& widget );
    void LayoutChildren( CWidget& widget );
    void LayoutScrollPanel( CScrollPanel& panel );
    bool ScrollPanelByKey( INPUT::KeyCode keyCode, UInt32 modifiers );
    void ShiftSubtree( CWidget& widget, Int32 dy );
    void PlaceWidget( CWidget& widget, const CRect& area, bool sizeFromArea );
    void ApplyLayoutResult( CWidget& widget, const CRect& rect );
    /** Updates the hover for the pointer position; the widget at the position (what HitTest finds, also when it takes no input) */
    CWidget* UpdatePointerTarget( void );
    void ForgetInteraction( CWidget* widget, bool widgetIsIntact );
    void ProcessPendingDestroys( void );
    CWidget* GetKeyboardTarget( void ) const;
    void SetHovered( CWidget* widget );
    void DispatchPointer( CWidget* target, const CORE::CEvent& eventId, TMouseButton button, UInt32 clickCount );
    bool AcceptsInput( const CWidget* widget ) const;
    CWidget* HitTestWidget( CWidget* widget, Int32 x, Int32 y ) const;
    CWidget* GetRootOf( CWidget* widget ) const;
    void CollectFocusable( CWidget* widget, TWidgetVector& focusable ) const;
    void FlushWidget( CWidget& widget );
    void ApplyPropertyToHandler( CWidget& widget, CWidgetHandler& handler, const CString& name, const CString& value );
    void MarkThemeDependentDirty( CWidget& widget );

    private:

    bool RegisterImageEntry( const CString& alias, const IMAGE::TPixelMapPtr& pixels, UInt32 density, bool premultiplied );

    CGUIContext( const CGUIContext& src );
    CGUIContext& operator=( const CGUIContext& src );

    bool HasHigherLayerTaking( bool pointer, bool keyboard ) const;

    /** Keeps the widgets that observers run for alive while an event is dispatched, see the implementation */
    class CDispatchScope;
    friend class CDispatchScope;

    typedef GUCEF::map< CString, TImageEntry > TImageMap;
    typedef GUCEF::map< CString, CTextureEntry > TTextureMap;

    /** An effect of the context, the CPU version the application gave for it, and a revision that goes up whenever it changes */
    class CEffectEntry
    {
        public:

        CEffectEntry( void );

        void SetEffect( const CGuiEffect& effect );

        const CGuiEffect& GetEffect( void ) const;

        void SetCpuEffect( CICpuEffect* cpuEffect );

        CICpuEffect* GetCpuEffect( void ) const;

        void SetRevision( UInt32 revision );

        UInt32 GetRevision( void ) const;

        /** Whether the driver could not compile it */
        void SetFailed( bool failed );

        bool GetFailed( void ) const;

        private:

        CGuiEffect m_effect;
        CICpuEffect* m_cpuEffect;
        UInt32 m_revision;
        bool m_failed;
    };
    typedef GUCEF::map< CString, CEffectEntry > TEffectMap;

    struct SVectorEntry
    {
        VECTORGFX::TDrawingNoLockPtr drawing;
        UInt32 revision;

        SVectorEntry( void ) : drawing(), revision( 0 ) {}
    };
    typedef GUCEF::map< CString, SVectorEntry > TVectorMap;
    typedef GUCEF::map< CString, TSkinNoLockPtr > TSkinMap;
    typedef GUCEF::map< CString, TBitmapFontPtr > TFontMap;
    typedef GUCEF::map< CString, CString > TFontFileMap;
    typedef GUCEF::map< CString, CWidgetHandler* > THandlerCache;

    /** A property a style of the theme sets */
    struct SThemeProperty
    {
        EWidgetProperty property;
        CString name;
        CWidgetPropertyValue value;
    };

    /** A style of the theme with the readings of its attributes */
    struct SThemeStyle
    {
        CString type;
        CString styleClass;
        CString name;
        bool hasState;
        GUCEF::vector< UInt32 > stateFlags;                 /**< CWidget::EState flags of the state names; 0 for a name that is none */
        GUCEF::vector< SThemeProperty > properties;

        SThemeStyle( void );
    };

    /** Where a style of the index sets a property: the style and the (last) mention of the property in it */
    struct SThemeIndexEntry
    {
        UInt32 style;
        UInt32 property;
    };

    typedef GUCEF::vector< SThemeIndexEntry > TThemeIndexVector;

    /** The styles of the theme by the property they set, in the order of the theme: a property that no style sets is found without looking at a style */
    typedef GUCEF::map< CString, TThemeIndexVector > TThemeCustomIndex;

    bool StyleMatches( const SThemeStyle& style, const CWidget& widget, bool ignoreState, Int32& score, UInt32& widgetState, bool& widgetStateKnown ) const;
    const CWidgetPropertyValue* FindThemeValue( const CWidget& widget, const TThemeIndexVector& index ) const;
    TBitmapFontPtr ResolveFontVariant( const CString& name ) const;
    TBitmapFontPtr FindFace( const CFontVariant& variant, UInt32 styleFlag ) const;

    void CompileTheme( void );
    void CompileThemeSkin( const CORE::CDataNode& skinNode );
    void MarkAllWidgetsDirty( void );

    CGUIDriver* m_driver;
    TWindowContextPtr m_windowContext;
    TWidgetSet m_widgets;
    TFormSet m_forms;
    TWidgetVector m_roots;
    TWidgetSet m_modalRoots;
    TWidgetSet m_dirtyWidgets;
    TWidgetSet m_updateWidgets;
    TImageMap m_images;
    TTextureMap m_textures;
    TEffectMap m_effects;
    UInt32 m_effectRevision;
    bool m_effectsEnabled;
    bool m_gpuEffectsSupported;
    CString m_gpuEffectsNote;
    TVectorMap m_vectorDrawings;
    VECTORGFX::CDrawingMeshCache m_meshCache;
    UInt32 m_vectorRevision;
    TSkinMap m_skins;
    TSkinMap m_themeSkins;
    TFontMap m_fonts;
    TFontFileMap m_fontFiles;
    mutable TFontMap m_fontVariants;
    THandlerCache m_handlerCache;
    CORE::CDataNode m_theme;
    GUCEF::vector< SThemeStyle > m_themeStyles;
    GUCEF::vector< UInt32 > m_themeStateStyles;
    TThemeIndexVector m_themeIndex[ EWidgetProperty_Count ];
    TThemeCustomIndex m_themeCustomIndex;
    UInt32 m_logicalWidth;
    UInt32 m_logicalHeight;
    UInt32 m_renderScale;
    Int32 m_layer;
    TPresentMode m_presentMode;
    CString m_presentFilter;
    TPresentFilterParameters m_presentFilterParameters;
    CString m_cursorImage;
    Int32 m_cursorHotspotX;
    Int32 m_cursorHotspotY;
    bool m_cursorVisible;
    bool m_pointerInPicture;
    TCursorShape m_systemCursorShape;
    TCursorShape m_cursorShapeOverride;
    bool m_cursorShapeOverridden;
    bool m_keyboardPassThrough;
    bool m_pointerPassThrough;
    bool m_adapterPointerEnabled;
    UInt32 m_previewConsumedButtons;    /**< the buttons whose press a preview consumed: their release is not for the widgets either */
    Int32 m_pointerX;
    Int32 m_pointerY;
    UInt32 m_buttonStates;
    UInt32 m_userInputSerial;
    UInt32 m_modifiers;
    CWidget* m_hovered;
    CWidget* m_pressed;
    TMouseButton m_pressedButton;
    UInt32 m_pressedMoveCount;
    CWidget* m_focus;
    TSoftKeyboardFollowMode m_softKeyboardFollowMode;
    bool m_softKeyboardWithHardwareKeyboard;
    TSoftKeyboardKindVector m_softKeyboardPreference;
    COnScreenKeyboardForm* m_builtinSoftKeyboard;       /**< owned by m_forms */
    CWidget* m_popup;
    CWidget* m_lastClickTarget;
    UInt64 m_lastClickTime;
    Int32 m_lastClickX;
    Int32 m_lastClickY;
    UInt32 m_clickCount;
    UInt64 m_timeInMs;
    UInt64 m_hoverStartTime;
    UInt64 m_lastRealTick;
    UInt32 m_uniqueCounter;
    bool m_layoutDirty;
    bool m_rootOrderDirty;
    bool m_inFlush;
    UInt32 m_dispatchDepth;
    TWidgetVector m_pendingDestroy;
    CTooltipService m_tooltips;
    CIDisplayTextTransform* m_displayTextTransform;
    UInt32 m_layoutRevision;
    CLayoutDebugOverlay* m_layoutDebugOverlay;
    typedef GUCEF::vector< CIGuiInputPreview* > TInputPreviewVector;
    TInputPreviewVector m_inputPreviews;
    CSpriteImageCache* m_spriteImages;  /**< made when it is asked for */
    bool m_renderRotationReported;     /**< the log has said once that the rotation and shear of a RenderTransform are not drawn */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CGUICONTEXT_H ? */
