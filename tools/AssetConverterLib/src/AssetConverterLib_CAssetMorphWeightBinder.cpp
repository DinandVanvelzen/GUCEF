/*
 *  AssetConverterLib: binds named morph weight channels to the meshes that show them
 *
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

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#include "AssetConverterLib_CAssetMorphWeightBinder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef GUCEF::vector< Int32 > TInt32Vector;

const CORE::CString BinderSource = "MorphWeightBinder";

CORE::CString
NameTail( const CORE::CString& name )
{GUCEF_TRACE;

    const CORE::CString::StringVector parts = name.ParseElements( '.', true );
    return parts.empty() ? name : parts.back();
}

/** The nodes of the subtree of 'root', the node itself first */
void
CollectSubtree( const CAssetScene& scene, UInt32 root, GUCEF::vector< UInt32 >& nodes )
{GUCEF_TRACE;

    nodes.push_back( root );
    for ( size_t i=0; i<nodes.size(); ++i )
    {
        const CAssetNode& node = scene.m_nodes[ nodes[ i ] ];
        for ( size_t c=0; c<node.children.size(); ++c )
        {
            const UInt32 child = node.children[ c ];
            if ( child < scene.m_nodes.size() && child != root )
                nodes.push_back( child );
        }
    }
}

CORE::CString
JoinNames( const CORE::CString::StringVector& names )
{GUCEF_TRACE;

    CORE::CString text;
    for ( size_t i=0; i<names.size(); ++i )
    {
        if ( i > 0 )
            text += ", ";
        text += names[ i ];
    }
    return text;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CAssetSubMesh::TMorphTargetVector*
CAssetMorphWeightBinder::GetTargets( const CAssetScene& scene, Int32 meshIndex )
{GUCEF_TRACE;

    if ( meshIndex < 0 || (size_t) meshIndex >= scene.m_meshes.size() )
        return GUCEF_NULL;
    const CAssetMesh& mesh = scene.m_meshes[ meshIndex ];
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        if ( !mesh.subMeshes[ s ].m_morphTargets.empty() )
            return &mesh.subMeshes[ s ].m_morphTargets;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Int32
CAssetMorphWeightBinder::FindTarget( const CAssetSubMesh::TMorphTargetVector& targets, const CORE::CString& name )
{GUCEF_TRACE;

    for ( size_t t=0; t<targets.size(); ++t )
        if ( targets[ t ].name == name )
            return (Int32) t;

    const CORE::CString tail = NameTail( name );
    for ( size_t t=0; t<targets.size(); ++t )
        if ( NameTail( targets[ t ].name ) == tail )
            return (Int32) t;
    return -1;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetMorphWeightBinder::Bind( CAssetScene& scene, CConversionReport* report )
{GUCEF_TRACE;

    UInt32 bound = 0;
    for ( size_t a=0; a<scene.m_animations.size(); ++a )
    {
        CAssetAnimation& animation = scene.m_animations[ a ];
        CAssetAnimation::TChannelVector result;
        CORE::CString::StringVector unmatched;
        bool changed = false;

        for ( size_t c=0; c<animation.channels.size(); ++c )
        {
            const CAssetAnimationChannel& channel = animation.channels[ c ];
            const size_t nameCount = channel.targetNames.size();
            if ( ANIMATIONPATH_WEIGHTS != channel.path || 0 == nameCount )
            {
                result.push_back( channel );
                continue;
            }

            const bool cubic = ANIMATIONINTERPOLATION_CUBICSPLINE == channel.interpolation;
            const size_t blocks = cubic ? 3 : 1;
            const size_t keyCount = channel.times.size();
            const bool shapeOk = channel.targetNode < scene.m_nodes.size() && channel.values.size() == keyCount * nameCount * blocks;

            CAssetAnimation::TChannelVector bindings;
            GUCEF::vector< bool > nameMatched( nameCount, false );
            if ( shapeOk )
            {
                GUCEF::vector< UInt32 > nodes;
                CollectSubtree( scene, channel.targetNode, nodes );
                for ( size_t n=0; n<nodes.size(); ++n )
                {
                    const CAssetNode& node = scene.m_nodes[ nodes[ n ] ];
                    const CAssetSubMesh::TMorphTargetVector* targets = GetTargets( scene, node.mesh );
                    if ( GUCEF_NULL == targets )
                        continue;

                    // the name that drives each target, -1 for none
                    TInt32Vector sourceOfTarget( targets->size(), -1 );
                    for ( size_t i=0; i<nameCount; ++i )
                    {
                        const Int32 t = FindTarget( *targets, channel.targetNames[ i ] );
                        if ( t >= 0 )
                        {
                            nameMatched[ i ] = true;
                            if ( sourceOfTarget[ t ] < 0 )
                                sourceOfTarget[ t ] = (Int32) i;
                        }
                    }
                    bool any = false;
                    for ( size_t t=0; t<sourceOfTarget.size(); ++t )
                        any = any || sourceOfTarget[ t ] >= 0;
                    if ( !any )
                        continue;

                    CAssetAnimationChannel bound;
                    bound.targetNode = nodes[ n ];
                    bound.path = ANIMATIONPATH_WEIGHTS;
                    bound.interpolation = channel.interpolation;
                    bound.times = channel.times;
                    const size_t targetCount = targets->size();
                    bound.values.reserve( keyCount * targetCount * blocks );
                    for ( size_t k=0; k<keyCount; ++k )
                    {
                        for ( size_t b=0; b<blocks; ++b )
                        {
                            const size_t base = ( k * blocks + b ) * nameCount;
                            for ( size_t t=0; t<targetCount; ++t )
                            {
                                if ( sourceOfTarget[ t ] >= 0 )
                                    bound.values.push_back( channel.values[ base + (size_t) sourceOfTarget[ t ] ] );
                                else if ( cubic && 1 != b )
                                    bound.values.push_back( 0.0f );
                                else
                                    bound.values.push_back( t < node.morphWeights.size() ? node.morphWeights[ t ] : (*targets)[ t ].defaultWeight );
                            }
                        }
                    }
                    bindings.push_back( bound );
                }
            }

            if ( bindings.empty() )
            {
                result.push_back( channel );
                if ( GUCEF_NULL != report )
                {
                    if ( shapeOk )
                        report->AddApproximation( BinderSource, animation.name, "weights of " + JoinNames( channel.targetNames ) + " have no mesh to drive" );
                    else
                        report->AddWarning( BinderSource, animation.name, "the weights channel of " + JoinNames( channel.targetNames ) + " does not hold one value per name and key; it is left unbound" );
                }
                continue;
            }

            for ( size_t i=0; i<nameCount; ++i )
            {
                if ( !nameMatched[ i ] )
                {
                    bool known = false;
                    for ( size_t u=0; u<unmatched.size() && !known; ++u )
                        known = unmatched[ u ] == channel.targetNames[ i ];
                    if ( !known )
                        unmatched.push_back( channel.targetNames[ i ] );
                }
            }
            for ( size_t b=0; b<bindings.size(); ++b )
                result.push_back( bindings[ b ] );
            ++bound;
            changed = true;
        }

        if ( changed )
            animation.channels = result;
        if ( GUCEF_NULL != report && !unmatched.empty() )
            report->AddInfo( BinderSource, animation.name, "the morph weights " + JoinNames( unmatched ) + " match no target of the meshes they drive" );
    }
    return bound;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
