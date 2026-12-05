/*
 *  gucefGEOMETRY: GUCEF module providing geometry: shapes, spaces and spatial queries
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

#ifndef GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#define GUCEF_GEOMETRY_CDEBUGDRAWLIST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATH_CTPOINT3D_H
#include "gucefMATH_CTPoint3D.h"
#define GUCEF_MATH_CTPOINT3D_H
#endif /* GUCEF_MATH_CTPOINT3D_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_GEOMETRY_MACROS_H
#include "gucefGEOMETRY_macros.h"
#define GUCEF_GEOMETRY_MACROS_H
#endif /* GUCEF_GEOMETRY_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GEOMETRY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  An engine-neutral list of debug primitives: coloured segments, triangles, spheres and text labels in world space
 *  (Float32), each tagged with a layer and draw flags. Producers (a transform gizmo, a skeleton overlay, physics debug
 *  views) fill it; a renderer (for example a glue plugin of a render engine) draws it, one batch per layer.
 *
 *  - Colours are packed 0xRRGGBBAA (MakeColour).
 *  - Layers 0 .. 31. GetLayerMask has bit 'layer' set for every layer that holds at least one primitive.
 *  - Flags: DRAWFLAG_XRAY marks a primitive that stays visible through occluders (the renderer draws its hidden parts
 *    translucent); DRAWFLAG_SOLID marks a sphere drawn filled instead of as a wire frame. Bits from DRAWFLAG_USER_FIRST
 *    up are free for producers and renderers to agree on.
 *  - Label text is copied into one shared character buffer (zero terminated); GetLabelText returns a pointer into it,
 *    valid until the next change of the list.
 *  - Memory: Reserve sizes every array once. Clear and ClearLayer keep the capacity, so a list that is refilled every
 *    frame within the reserved sizes does not allocate (CString label overloads read the string, they do not copy it).
 *    Adding past a reserved size grows the array as a GUCEF::vector does.
 *  - Not thread-safe; a value type (copying copies the arrays).
 */
class GUCEF_GEOMETRY_PUBLIC_CPP CDebugDrawList
{
    public:

    typedef MATH::CTPoint3D< Float32 > TPoint;
    typedef MATH::CTVector3D< Float32 > TVector;

    enum { LayerCount = 32 };

    enum EDrawFlags
    {
        DRAWFLAG_NONE       = 0 ,
        DRAWFLAG_XRAY       = 1 ,   /**< visible through occluders */
        DRAWFLAG_SOLID      = 2 ,   /**< spheres: filled instead of wire */
        DRAWFLAG_USER_FIRST = 16    /**< the first bit free for producers and renderers */
    };

    struct SSegment
    {
        TPoint start;
        TPoint end;
        UInt32 colour;
        UInt8 layer;
        UInt8 flags;
    };

    struct STriangle
    {
        TPoint a;
        TPoint b;
        TPoint c;
        UInt32 colour;
        UInt8 layer;
        UInt8 flags;
    };

    struct SSphere
    {
        TPoint centre;
        Float32 radius;
        UInt32 colour;
        UInt8 layer;
        UInt8 flags;
    };

    struct SLabel
    {
        TPoint position;
        UInt32 textOffset;      /**< in the shared text buffer */
        UInt32 textLength;      /**< in bytes, without the terminator */
        UInt32 colour;
        UInt8 layer;
        UInt8 flags;
    };

    CDebugDrawList( void );

    /** 0xRRGGBBAA from four bytes */
    static GUCEF_GEOMETRY_FORCE_INLINE UInt32 MakeColour( UInt8 r, UInt8 g, UInt8 b, UInt8 a )
    {
        return ( (UInt32) r << 24 ) | ( (UInt32) g << 16 ) | ( (UInt32) b << 8 ) | (UInt32) a;
    }

    /** Sizes the arrays for the given counts (and label text bytes, terminators included) */
    void Reserve( UInt32 segments, UInt32 triangles, UInt32 spheres, UInt32 labels, UInt32 textBytes );

    /** Removes every primitive; keeps the capacity */
    void Clear( void );

    /** Removes the primitives of one layer, keeping the order of the others; keeps the capacity (label text of the layer stays in the buffer until Clear) */
    void ClearLayer( UInt8 layer );

    void AddSegment( const TPoint& start, const TPoint& end, UInt32 colour, UInt8 layer, UInt8 flags );
    void AddTriangle( const TPoint& a, const TPoint& b, const TPoint& c, UInt32 colour, UInt8 layer, UInt8 flags );
    void AddSphere( const TPoint& centre, Float32 radius, UInt32 colour, UInt8 layer, UInt8 flags );

    /** Adds a label; 'text' is copied ('length' bytes, or up to the terminator when length is 0xFFFFFFFF) */
    void AddLabel( const TPoint& position, const char* text, UInt32 length, UInt32 colour, UInt8 layer, UInt8 flags );
    void AddLabel( const TPoint& position, const CORE::CString& text, UInt32 colour, UInt8 layer, UInt8 flags );

    /** A circle as 'segmentCount' segments around 'axis' (need not be unit length; nothing is added for a zero axis) */
    void AddCircle( const TPoint& centre, const TVector& axis, Float32 radius, UInt32 segmentCount, UInt32 colour, UInt8 layer, UInt8 flags );

    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetSegmentCount( void ) const { return (UInt32) m_segments.size(); }
    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetTriangleCount( void ) const { return (UInt32) m_triangles.size(); }
    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetSphereCount( void ) const { return (UInt32) m_spheres.size(); }
    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetLabelCount( void ) const { return (UInt32) m_labels.size(); }

    GUCEF_GEOMETRY_FORCE_INLINE const SSegment& GetSegment( UInt32 index ) const { return m_segments[ index ]; }
    GUCEF_GEOMETRY_FORCE_INLINE const STriangle& GetTriangle( UInt32 index ) const { return m_triangles[ index ]; }
    GUCEF_GEOMETRY_FORCE_INLINE const SSphere& GetSphere( UInt32 index ) const { return m_spheres[ index ]; }
    GUCEF_GEOMETRY_FORCE_INLINE const SLabel& GetLabel( UInt32 index ) const { return m_labels[ index ]; }

    /** The zero terminated text of a label */
    GUCEF_GEOMETRY_FORCE_INLINE const char* GetLabelText( UInt32 index ) const { return &m_text[ m_labels[ index ].textOffset ]; }

    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetSegmentCapacity( void ) const { return (UInt32) m_segments.capacity(); }
    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetTriangleCapacity( void ) const { return (UInt32) m_triangles.capacity(); }
    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetSphereCapacity( void ) const { return (UInt32) m_spheres.capacity(); }
    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetLabelCapacity( void ) const { return (UInt32) m_labels.capacity(); }
    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetTextCapacity( void ) const { return (UInt32) m_text.capacity(); }

    /** True when no primitive is held */
    bool IsEmpty( void ) const;

    /** Bit 'layer' is set for every layer that holds a primitive */
    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetLayerMask( void ) const { return m_layerMask; }

    /** The number of primitives (of all kinds) in a layer */
    UInt32 GetPrimitiveCount( UInt8 layer ) const;

    /** The number of primitives (of all kinds) whose flags contain all bits of 'flags' */
    UInt32 GetPrimitiveCountWithFlags( UInt8 flags ) const;

    private:

    void RecomputeLayerMask( void );

    GUCEF::vector< SSegment > m_segments;
    GUCEF::vector< STriangle > m_triangles;
    GUCEF::vector< SSphere > m_spheres;
    GUCEF::vector< SLabel > m_labels;
    GUCEF::vector< char > m_text;
    UInt32 m_layerMask;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace GEOMETRY */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GEOMETRY_CDEBUGDRAWLIST_H ? */
