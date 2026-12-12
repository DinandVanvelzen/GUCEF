/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

#ifndef GUCEF_VECTORGFX_CDRAWING_H
#define GUCEF_VECTORGFX_CDRAWING_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CNOLOCK_H
#include "gucefMT_CNoLock.h"
#define GUCEF_MT_CNOLOCK_H
#endif /* GUCEF_MT_CNOLOCK_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#include "gucefVECTORGFX_CDrawingParameters.h"
#define GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#endif /* GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H ? */

#ifndef GUCEF_VECTORGFX_SDRAWINGPARAMETERRULE_H
#include "gucefVECTORGFX_SDrawingParameterRule.h"
#define GUCEF_VECTORGFX_SDRAWINGPARAMETERRULE_H
#endif /* GUCEF_VECTORGFX_SDRAWINGPARAMETERRULE_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGSTYLE_H
#include "gucefVECTORGFX_CDrawingStyle.h"
#define GUCEF_VECTORGFX_CDRAWINGSTYLE_H
#endif /* GUCEF_VECTORGFX_CDRAWINGSTYLE_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGNODE_H
#include "gucefVECTORGFX_CDrawingNode.h"
#define GUCEF_VECTORGFX_CDRAWINGNODE_H
#endif /* GUCEF_VECTORGFX_CDRAWINGNODE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/


/**
 *  A drawing: a size in drawing units, default parameters, named styles and a tree of nodes. It is drawn at any size by CDrawingRenderer.
 *
 *  The DataNode form (to JSON or XML with the codec plugins; the native file extension is .gupvgfx): the attributes format
 *  ("gupvgfx"), version (1), width and height; the children 'params' (a parameter per attribute), 'fonts' (a font name per attribute, the path of the font file as the value), 'rules' (children with a 'when' and a
 *  'set' child: parameters that follow from others), 'styles' (a child per style, by name) and 'nodes' (a child per root node, in drawing order; in JSON an array). Numbers are written with at most six decimals.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CDrawing : public CORE::CIDataNodeSerializable
{
    public:

    typedef GUCEF::map< CORE::CString, CDrawingStyle >  TStyleMap;
    typedef GUCEF::map< CORE::CString, CORE::CString >  TFontMap;

    static const char* FormatName( void ) { return "gupvgfx"; }
    static UInt32 FormatVersion( void ) { return 1; }

    CDrawing( void );

    CDrawing( const CDrawing& src );

    virtual ~CDrawing() GUCEF_VIRTUAL_OVERRIDE;

    CDrawing& operator=( const CDrawing& src );

    void Clear( void );

    /** The size of the drawing in drawing units: what a fit to a target maps to the target */
    void SetSize( Float64 width, Float64 height );
    Float64 GetWidth( void ) const;
    Float64 GetHeight( void ) const;

    CDrawingParameters& GetParameters( void );
    const CDrawingParameters& GetParameters( void ) const;

    TStyleMap& GetStyles( void );
    const TStyleMap& GetStyles( void ) const;

    /**
     *  The fonts that the text of the drawing uses: the name that the text nodes give to the file of the font, by a path that is relative to
     *  the file of the drawing (CDrawingLoader opens them)
     */
    TFontMap& GetFonts( void );
    const TFontMap& GetFonts( void ) const;

    GUCEF::vector< SDrawingParameterRule >& GetRules( void );
    const GUCEF::vector< SDrawingParameterRule >& GetRules( void ) const;

    /**
     *  The parameters to draw with: the defaults of the drawing, the values that the rules give for the parameters the caller gave, and
     *  the values of the caller over those.
     */
    void ResolveParameters( const CDrawingParameters& caller, CDrawingParameters& parameters ) const;

    /**
     *  The settings that hold for a node with the parameters: the named style (resolved for the parameters) with the settings of the node over it.
     *  False when the node names a style that the drawing does not have.
     */
    bool ResolveNodeStyle( const CDrawingParameters& parameters, const CDrawingNode& node, SDrawingStyleSettings& settings ) const;

    /** The style of the name, or NULL */
    const CDrawingStyle* FindStyle( const CORE::CString& name ) const;

    /** A node at the end of the drawing (drawn last, on top), owned by the drawing from now on */
    CDrawingNode* AddNode( CDrawingNode* node );

    UInt32 GetNodeCount( void ) const;

    /** The root nodes, in drawing order (CDrawingLoader walks them to load what the 'use' nodes name) */
    GUCEF::vector< CDrawingNode* >& GetNodes( void );
    const GUCEF::vector< CDrawingNode* >& GetNodes( void ) const;

    const CDrawingNode& GetNode( UInt32 index ) const;

    CDrawingNode& GetNode( UInt32 index );

    bool operator==( const CDrawing& other ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    Float64 m_width;
    Float64 m_height;
    CDrawingParameters m_parameters;
    TStyleMap m_styles;
    TFontMap m_fonts;
    GUCEF::vector< SDrawingParameterRule > m_rules;
    GUCEF::vector< CDrawingNode* > m_nodes;
};

typedef CORE::CTSharedPtr< CDrawing, MT::CNoLock >  TDrawingNoLockPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CDRAWING_H ? */
