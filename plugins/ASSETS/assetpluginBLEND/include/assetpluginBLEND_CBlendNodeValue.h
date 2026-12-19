/*
 *  assetpluginBLEND: The value of a socket of a node tree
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEVALUE_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEVALUE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#include "assetpluginBLEND_CBlendStructView.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What a socket of a node tree holds, as far as it can be carried over to a material: nothing, constant numbers, the
 *  texels of an image (a channel of them, with a scale and a bias that math nodes between the image and the socket
 *  add, and a colour that it is multiplied with), or something that is not carried over (the type name of the node that
 *  makes it). A value type.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendNodeValue
{
    public:

    enum EKind
    {
        KIND_NONE = 0,
        KIND_CONSTANT,
        KIND_IMAGE,
        KIND_UNSUPPORTED
    };

    CBlendNodeValue( void );

    EKind GetKind( void ) const;
    bool IsNone( void ) const;
    bool IsConstant( void ) const;
    bool IsImage( void ) const;
    bool IsUnsupported( void ) const;

    /** A constant of one to four numbers */
    void SetConstant( const Float32* values, UInt32 count );
    void SetConstant( Float32 value );
    UInt32 GetConstantCount( void ) const;

    /** Number 'index' of the constant; the last number when the constant has fewer, so a grey constant reads as a colour */
    Float32 GetConstant( UInt32 index ) const;

    /** The texels of the image of an Image Texture node: 'channel' -1 for the colour, 0 to 3 for R, G, B or A */
    void SetImage( const CBlendStructView& imageNode, Int32 channel );
    const CBlendStructView& GetImageNode( void ) const;
    Int32 GetImageChannel( void ) const;

    /** Keeps the image and takes another channel of its texels */
    void SetImageChannel( Int32 channel );

    /** texel * scale + bias, for the channels of the value */
    Float32 GetScale( void ) const;
    Float32 GetBias( void ) const;
    void SetScaleBias( Float32 scale, Float32 bias );

    /** Whether scale and bias are 1 and 0 */
    bool IsIdentityScaleBias( void ) const;

    /** The colour that the texels are multiplied with, white without */
    Float32 GetTint( UInt32 index ) const;
    void SetTint( const Float32* rgba );
    bool HasTint( void ) const;

    /** The node that maps the texture coordinates of the image (a Mapping node), invalid when the coordinates are the UV map */
    const CBlendStructView& GetMappingNode( void ) const;
    void SetMappingNode( const CBlendStructView& node );

    /** The name of the UV map that the coordinates come from, empty for the first one */
    const CORE::CString& GetUvMapName( void ) const;
    void SetUvMapName( const CORE::CString& name );

    /** Whether the coordinates of the image are something other than a UV map (generated, object, camera ...) */
    bool HasOtherCoordinates( void ) const;
    void SetHasOtherCoordinates( bool isOther );

    /** What was changed to carry the value over, empty for an exact value (a mix of two images of which one was taken, for one) */
    const CORE::CString& GetApproximation( void ) const;
    void SetApproximation( const CORE::CString& note );

    /** The type name of the node that is not carried over */
    void SetUnsupported( const CORE::CString& nodeName );
    const CORE::CString& GetUnsupportedNode( void ) const;

    private:

    EKind m_kind;
    Float32 m_constant[ 4 ];
    UInt32 m_constantCount;
    CBlendStructView m_imageNode;
    Int32 m_imageChannel;
    Float32 m_scale;
    Float32 m_bias;
    Float32 m_tint[ 4 ];
    bool m_hasTint;
    CBlendStructView m_mappingNode;
    CORE::CString m_uvMapName;
    bool m_hasOtherCoordinates;
    CORE::CString m_unsupportedNode;
    CORE::CString m_approximation;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEVALUE_H ? */
