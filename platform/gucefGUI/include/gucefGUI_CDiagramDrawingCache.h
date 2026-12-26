/*
 *  gucefGUI: the drawings of a diagram as the GUI knows them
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

#ifndef GUCEF_GUI_CDIAGRAMDRAWINGCACHE_H
#define GUCEF_GUI_CDIAGRAMDRAWINGCACHE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWING_H
#include "gucefVECTORGFX_CDrawing.h"
#define GUCEF_VECTORGFX_CDRAWING_H
#endif /* GUCEF_VECTORGFX_CDRAWING_H ? */

#ifndef GUCEF_GUI_MACROS_H
#include "gucefGUI_macros.h"
#define GUCEF_GUI_MACROS_H
#endif /* GUCEF_GUI_MACROS_H ? */

namespace GUCEF { namespace VECTORGFX { class CBoardConnectorRoute; class CBoardContext; class CBoardController; class CBoardDrawingOptions; struct SRgba8; } }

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

class CGUIContext;

/*-------------------------------------------------------------------------*/

/**
 *  Registers the drawings of the elements of a board with the GUI context, each under a name of its own, and only those
 *  again that changed. A drawing that changed gets another name, so that no driver shows an old one.
 *
 *  A mesh belongs to a size in pixels. The number of meshes that a frame may make is limited: BeginFrame() gives it, and
 *  a drawing at a size it was not shown in before is refused once they are used up.
 */
class GUCEF_GUI_PUBLIC_CPP CDiagramDrawingCache
{
    public:

    explicit CDiagramDrawingCache( CGUIContext& context );

    ~CDiagramDrawingCache();

    void BeginFrame( UInt32 maxNewMeshes );

    /** How many drawings were refused since BeginFrame() */
    UInt32 GetRefusedCount( void ) const;

    /** How many drawings were made since the cache exists */
    UInt32 GetMadeCount( void ) const;

    /** Drops drawings that the frame did not show, the oldest first, when there are too many */
    void EndFrame( void );

    /**
     *  The name for CDrawSurface::DrawVector() of an element, a node with its attachments or a connector, to be drawn with the size
     *  in pixels. False, with an empty name, for an element without a drawing; false with a name for one that is refused in this frame
     */
    bool GetDrawing( VECTORGFX::CBoardController& board, UInt64 elementId, const VECTORGFX::CBoardDrawingOptions& options, Int32 width, Int32 height, CString& name );

    /** The label of a connector with its size in the scene; false for one without a text */
    bool GetConnectorLabel( VECTORGFX::CBoardController& board, UInt64 connectorId, const VECTORGFX::CBoardDrawingOptions& options, CString& name, Float64& width, Float64& height );

    /** A text on a plate (CBoardDrawingBuilder::BuildSymbol()) */
    CString GetSymbol( const VECTORGFX::CBoardContext& context, const CString& text, const VECTORGFX::SRgba8& plate, const VECTORGFX::SRgba8& letters );

    /** An order arrow */
    CString GetOrderArrow( const VECTORGFX::CBoardConnectorRoute& arrow, const VECTORGFX::CBoardDrawingOptions& options );

    /** The connection that a gesture shows */
    CString GetPreviewRoute( const VECTORGFX::CBoardController& board, const VECTORGFX::CBoardConnectorRoute& route, const VECTORGFX::CBoardDrawingOptions& options );

    void Invalidate( UInt64 elementId );

    /** Takes every drawing out of the context */
    void Clear( void );

    UInt32 GetCount( void ) const;

    private:

    /** A registered drawing and what it was made for */
    class CEntry
    {
        public:

        CEntry( void );

        /** Empty for an element that has no drawing */
        const CString& GetName( void ) const { return m_name; }
        void SetName( const CString& value ) { m_name = value; }

        UInt64 GetRevision( void ) const { return m_revision; }
        void SetRevision( UInt64 value ) { m_revision = value; }

        /** Selected, simplified and highlighted as flags */
        UInt32 GetLook( void ) const { return m_look; }
        void SetLook( UInt32 value ) { m_look = value; }

        /** 0 for a drawing that is the same at every zoom */
        Float64 GetZoom( void ) const { return m_zoom; }
        void SetZoom( Float64 value ) { m_zoom = value; }

        Float64 GetWidth( void ) const { return m_width; }
        void SetWidth( Float64 value ) { m_width = value; }

        Float64 GetHeight( void ) const { return m_height; }
        void SetHeight( Float64 value ) { m_height = value; }

        UInt64 GetLastFrame( void ) const { return m_lastFrame; }
        void SetLastFrame( UInt64 value ) { m_lastFrame = value; }

        /** In pixels, that the drawing was shown with */
        const GUCEF::vector< UInt64 >& GetSizes( void ) const { return m_sizes; }
        GUCEF::vector< UInt64 >& GetSizes( void ) { return m_sizes; }

        private:

        CString m_name;
        UInt64 m_revision;
        UInt32 m_look;
        Float64 m_zoom;
        Float64 m_width;
        Float64 m_height;
        UInt64 m_lastFrame;
        GUCEF::vector< UInt64 > m_sizes;
    };
    typedef GUCEF::map< UInt64, CEntry > TElementMap;
    typedef GUCEF::map< CString, CEntry > TNamedMap;

    CDiagramDrawingCache( const CDiagramDrawingCache& src );              /**< not implemented */
    CDiagramDrawingCache& operator=( const CDiagramDrawingCache& src );   /**< not implemented */

    void Register( CEntry& entry, const VECTORGFX::TDrawingNoLockPtr& drawing );
    void Drop( CEntry& entry );
    bool MayDraw( CEntry& entry, Int32 width, Int32 height );
    template< typename TMap >
    void Trim( TMap& entries, UInt32 maxCount );

    CGUIContext* m_context;
    TElementMap m_elements;
    TElementMap m_labels;
    TNamedMap m_symbols;
    TNamedMap m_arrows;
    CEntry m_preview;
    CString m_prefix;
    UInt32 m_made;
    UInt32 m_newMeshes;
    UInt32 m_refused;
    UInt64 m_frame;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CDIAGRAMDRAWINGCACHE_H ? */
