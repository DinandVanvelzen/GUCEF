/*
 *  assetpluginUNREAL: The parameters of a material after its instance chain is resolved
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRESOLVEDMATERIAL_H
#include "assetpluginUNREAL_CUnrealResolvedMaterial.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRESOLVEDMATERIAL_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRESOLVEDMATERIAL_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealResolvedMaterial::CUnrealResolvedMaterial( void )
    : name()
    , masterPath()
    , chain()
    , problems()
    , scalars()
    , colours()
    , textures()
    , sampledTextures()
    , switches()
    , blendMode()
    , shadingModel()
    , materialDomain()
    , decalBlendMode()
    , twoSided( false )
    , opacityMaskClipValue( 0.3333 )
    , hasTwoSided( false )
    , hasClipValue( false )
    , translucencyLightingMode()
    , refractionMode()
    , subsurfaceProfile()
    , tangentSpaceNormal( true )
    , ditherOpacityMask( false )
    , fullyRough( false )
    , numCustomizedUVs( 0 )
    , graph()
    , atlasPaths()
    , atlasRows()
    , layerStack()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnrealResolvedMaterial::SLayerStack::IsEmpty( void ) const
{GUCEF_TRACE;

    return layers.empty();
}

/*-------------------------------------------------------------------------*/

bool
CUnrealResolvedMaterial::SLayerStack::IsVisible( UInt32 layer ) const
{GUCEF_TRACE;

    return 0 == layer || layer >= visible.size() || visible[ layer ];
}

/*-------------------------------------------------------------------------*/

bool
CUnrealResolvedMaterial::ReadLayerStack( const CORE::CDataNode& layers, SLayerStack& stack )
{GUCEF_TRACE;

    SLayerStack read;
    const CORE::CDataNode* layerArray = layers.FindChild( "Layers" );
    const CORE::CDataNode* blendArray = layers.FindChild( "Blends" );
    for ( UInt32 i=0; GUCEF_NULL != layerArray && i<layerArray->GetNrOfDirectChildNodes(); ++i )
        read.layers.push_back( layerArray->GetChildAtIndex( i )->GetAttributeValue( "path" ).AsString() );
    for ( UInt32 i=0; GUCEF_NULL != blendArray && i<blendArray->GetNrOfDirectChildNodes(); ++i )
        read.blends.push_back( blendArray->GetChildAtIndex( i )->GetAttributeValue( "path" ).AsString() );
    if ( read.layers.empty() )
        return false;
    const CORE::CDataNode* states = layers.FindChild( "LayerStates" );
    static const char* const editorOnly[] = { "EditorOnly", "EditorOnlyData", GUCEF_NULL };
    for ( const char* const* e = editorOnly; GUCEF_NULL == states && GUCEF_NULL != *e; ++e )
    {
        const CORE::CDataNode* data = layers.FindChild( *e );
        states = GUCEF_NULL != data ? data->FindChild( "LayerStates" ) : GUCEF_NULL;
    }
    for ( UInt32 i=0; GUCEF_NULL != states && i<states->GetNrOfDirectChildNodes(); ++i )
        read.visible.push_back( states->GetChildAtIndex( i )->GetValue().AsBool( true ) );
    stack = read;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealResolvedMaterial::HasScalar( const CORE::CString& parameter ) const
{GUCEF_TRACE;

    return scalars.find( parameter ) != scalars.end();
}

/*-------------------------------------------------------------------------*/

bool
CUnrealResolvedMaterial::HasColour( const CORE::CString& parameter ) const
{GUCEF_TRACE;

    return colours.find( parameter ) != colours.end();
}

/*-------------------------------------------------------------------------*/

bool
CUnrealResolvedMaterial::HasTexture( const CORE::CString& parameter ) const
{GUCEF_TRACE;

    return textures.find( parameter ) != textures.end();
}

/*-------------------------------------------------------------------------*/

bool
CUnrealResolvedMaterial::HasSwitch( const CORE::CString& parameter ) const
{GUCEF_TRACE;

    return switches.find( parameter ) != switches.end();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealResolvedMaterial::ParameterKey( const CORE::CString& name, const CORE::CString& association, Int32 index )
{GUCEF_TRACE;

    if ( association.HasSubstr( "LayerParameter" ) >= 0 )
        return name + "@L" + CORE::Int32ToString( index );
    if ( association.HasSubstr( "BlendParameter" ) >= 0 )
        return name + "@B" + CORE::Int32ToString( index );
    return name;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealResolvedMaterial::CollectionKey( const CORE::CString& collectionPath, const CORE::CString& parameter )
{GUCEF_TRACE;

    return collectionPath + ':' + parameter;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
