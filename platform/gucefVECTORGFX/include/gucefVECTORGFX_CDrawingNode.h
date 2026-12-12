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

#ifndef GUCEF_VECTORGFX_CDRAWINGNODE_H
#define GUCEF_VECTORGFX_CDRAWINGNODE_H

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

#ifndef GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#include "gucefVECTORGFX_CDrawingParameters.h"
#define GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#endif /* GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGVALUE_H
#include "gucefVECTORGFX_CDrawingValue.h"
#define GUCEF_VECTORGFX_CDRAWINGVALUE_H
#endif /* GUCEF_VECTORGFX_CDRAWINGVALUE_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGUSEPARAMETER_H
#include "gucefVECTORGFX_CDrawingUseParameter.h"
#define GUCEF_VECTORGFX_CDRAWINGUSEPARAMETER_H
#endif /* GUCEF_VECTORGFX_CDRAWINGUSEPARAMETER_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGSCATTERINSTANCE_H
#include "gucefVECTORGFX_CDrawingScatterInstance.h"
#define GUCEF_VECTORGFX_CDRAWINGSCATTERINSTANCE_H
#endif /* GUCEF_VECTORGFX_CDRAWINGSCATTERINSTANCE_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGCONDITION_H
#include "gucefVECTORGFX_CDrawingCondition.h"
#define GUCEF_VECTORGFX_CDRAWINGCONDITION_H
#endif /* GUCEF_VECTORGFX_CDRAWINGCONDITION_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGSTYLE_H
#include "gucefVECTORGFX_CDrawingStyle.h"
#define GUCEF_VECTORGFX_CDRAWINGSTYLE_H
#endif /* GUCEF_VECTORGFX_CDRAWINGSTYLE_H ? */

#ifndef GUCEF_VECTORGFX_SDRAWINGTEXTSPEC_H
#include "gucefVECTORGFX_SDrawingTextSpec.h"
#define GUCEF_VECTORGFX_SDRAWINGTEXTSPEC_H
#endif /* GUCEF_VECTORGFX_SDRAWINGTEXTSPEC_H ? */

#ifndef GUCEF_VECTORGFX_CSHAPEPATH_H
#include "gucefVECTORGFX_CShapePath.h"
#define GUCEF_VECTORGFX_CSHAPEPATH_H
#endif /* GUCEF_VECTORGFX_CSHAPEPATH_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CNOLOCK_H
#include "gucefMT_CNoLock.h"
#define GUCEF_MT_CNOLOCK_H
#endif /* GUCEF_MT_CNOLOCK_H ? */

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


class CDrawing;

/** What a node of a drawing is */
enum EDrawingNodeKind
{
    DRAWINGNODE_SHAPE = 0 ,     /**< a shape that is filled and stroked */
    DRAWINGNODE_GROUP     ,     /**< children that share a transform, an opacity, a clip and a condition */
    DRAWINGNODE_USE       ,     /**< another drawing, placed in a rectangle of this one with parameters of its own */
    DRAWINGNODE_SCATTER         /**< instances of the children at places that a seed gives, for starfields and sparkles */
};
typedef enum EDrawingNodeKind TDrawingNodeKind;

/** How the outline of a shape is given */
enum EDrawingGeometry
{
    DRAWINGGEOMETRY_NONE = 0 ,
    DRAWINGGEOMETRY_PATH     ,  /**< path data text */
    DRAWINGGEOMETRY_RECT     ,  /**< x, y, width, height and corner radii */
    DRAWINGGEOMETRY_ELLIPSE  ,  /**< centre x, centre y, radius x, radius y */
    DRAWINGGEOMETRY_TEXT        /**< the outline of a text (see SDrawingTextSpec) */
};
typedef enum EDrawingGeometry TDrawingGeometry;

/** The most levels of drawings in drawings (a drawing that is used by a drawing that is used by a drawing...) that are loaded or drawn */
#define GUCEF_VECTORGFX_MAXUSEDEPTH 8

/** The most instances a scatter node makes; more are asked for and made as many */
#define GUCEF_VECTORGFX_MAXSCATTERCOUNT 5000

/**
 *  A node of a drawing: a shape, a group, a 'use' of another drawing or a 'scatter' of instances. The members are public as the node is a record of the document; the sizes of a rectangle or
 *  an ellipse are values that can be parameters, so a plate can follow the size it is drawn at.
 *
 *  DataNode form (every child of the 'nodes' child of the drawing and of a group; in JSON that is an array of objects): type (shape or group), id, style (name of a style of the
 *  drawing), transform ("a b c d e f"), path (path data), rect ("x y width height"), radius ("rx ry" or "r", for a rectangle), ellipse ("cx cy rx ry"), the attributes of a text (see SDrawingTextSpec), clip (path data),
 *  the settings of a style (they are laid over the named style), an 'overrides' child, a 'when' child (the condition) and for a group a 'nodes' child with the child nodes.
 *  Opacity is part of the style, of a group too: the children of a group with an opacity are drawn as one picture and that is blended.
 *
 *  A 'use' node (type "use") has the attributes drawing (the path of another drawing, relative to the file of this one), rect ("x y width height", where the other drawing is placed) and a
 *  'params' child whose attributes are the parameters that the other drawing is drawn with (values are calculated with the parameters of this drawing, as always). CDrawingLoader
 *  loads the drawing, and a drawing that declares the parameters width and height is given the size of the rectangle and is placed with a translation only; any other is stretched to fill it.
 *
 *  A 'scatter' node (type "scatter") has the attributes rect ("x y width height", where the instances are), seed and count (at most GUCEF_VECTORGFX_MAXSCATTERCOUNT), the ranges "min max" (one number
 *  is both) size, alpha (the opacity of an instance) and rotation (in degrees), and the children that are drawn at every instance, around the point 0, 0 at the size of 1. The instance numbers are
 *  made by a generator with a fixed algorithm, so a seed gives the same picture everywhere. The opacity of the node itself is the style's, as for a group.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CDrawingNode
{
    public:

    CDrawingNode( void );

    CDrawingNode( const CDrawingNode& src );

    ~CDrawingNode();

    CDrawingNode& operator=( const CDrawingNode& src );

    TDrawingNodeKind kind;
    CORE::CString id;
    CORE::CString styleName;
    CDrawingStyle style;
    CDrawingCondition when;
    bool hasTransform;
    CAffine2D transform;
    TDrawingGeometry geometry;
    CORE::CString pathData;
    CDrawingValue rect[ 6 ];                            /**< x, y, width, height, radius x, radius y; an ellipse uses the first four */
    SDrawingTextSpec text;                              /**< the text of a text shape */
    CORE::CString clipData;                             /**< path data of the clip of a group, or empty */
    GUCEF::vector< CDrawingNode* > children;            /**< owned */

    // a 'use' node: rect[ 0 .. 3 ] is where the drawing goes
    CORE::CString useDrawingPath;                       /**< the path of the drawing as written: relative to the file of the drawing that holds the node */
    CORE::CString useResolvedPath;                      /**< the path as it was loaded, for the fonts of the drawing; set by the loader */
    CORE::CTSharedPtr< CDrawing, MT::CNoLock > useDrawing; /**< the drawing, set by the loader (or by code that builds drawings); a node without it draws nothing */
    GUCEF::vector< CDrawingUseParameter > useParameters;

    // a 'scatter' node: rect[ 0 .. 3 ] is the area; seed, count, size min and max, alpha min and max, rotation min and max
    CDrawingValue scatter[ 8 ];

    /** Sets the outline from a path, as path data with six decimals */
    void SetPath( const CShapePath& path );

    /** A child at the end, owned by the node from now on */
    CDrawingNode* AddChild( CDrawingNode* child );

    /** The clip of a group with the values of the parameters ({expressions} in its path data are calculated); false when it does not parse */
    bool BuildClipPath( const CDrawingParameters& parameters, CShapePath& path ) const;

    /** The outline of the node with the values of the parameters; false when the geometry is not valid (path data that does not parse) */
    bool BuildPath( const CDrawingParameters& parameters, CShapePath& path ) const;

    /**
     *  For a 'use' node: the parameters that the placed drawing is rendered with and where it goes, with the parameters of the drawing that holds the node. 'childParameters' is the
     *  complete set for the drawing that is placed, and 'placement' takes its units to those of this node (a translation when the drawing has the parameters width and height, which then are the
     *  size of the rectangle, else a translation and a scale that stretches the size of the drawing to the rectangle). False when there is nothing to draw: no drawing loaded or an empty rectangle.
     */
    bool ResolveUse( const CDrawingParameters& parentParameters, CDrawingParameters& childParameters, CAffine2D& placement ) const;

    /** For a 'scatter' node: the instances, in the order of the generator; at most GUCEF_VECTORGFX_MAXSCATTERCOUNT */
    void BuildScatter( const CDrawingParameters& parameters, GUCEF::vector< CDrawingScatterInstance >& instances ) const;

    bool operator==( const CDrawingNode& other ) const;

    /** Adds the node as a 'node' child of the parent */
    bool Write( CORE::CDataNode& parent ) const;

    bool Read( const CORE::CDataNode& node );

    private:

    void Clear( void );
    void CopyFrom( const CDrawingNode& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CDRAWINGNODE_H ? */
