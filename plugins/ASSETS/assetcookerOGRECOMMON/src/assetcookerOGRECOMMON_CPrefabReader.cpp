/*
 *  assetcookerOGRECOMMON: what the cookers of the Ogre lines share: names, script writers and tables without Ogre itself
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

#include "assetcookerOGRECOMMON_CPrefabReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

void
CPrefabReader::Read( const CORE::CDataNode& sidecar                    ,
                     const ASSETCONVERTER::CAssetScene& scene          ,
                     const CORE::CString& reportSource                 ,
                     ASSETCONVERTER::CConversionReport& report         ,
                     TPrefabVector& prefabs                            )
{GUCEF_TRACE;

    const CORE::CDataNode* list = sidecar.FindChild( "prefabs" );
    if ( GUCEF_NULL == list )
        return;
    CORE::CDataNode::const_iterator i = list->ConstBegin();
    while ( i != list->ConstEnd() )
    {
        const CORE::CDataNode& entry = *(*i);
        ++i;
        const Int32 root = scene.FindNode( entry.GetAttributeValueOrChildValueByName( "root" ).AsString() );
        if ( root < 0 )
        {
            report.AddWarning( reportSource, entry.GetAttributeValueOrChildValueByName( "name" ).AsString(), "the root node of the prefab is not in the intermediate: no scene file for it" );
            continue;
        }
        ASSETCONVERTER::CAssetPrefab prefab;
        prefab.name = entry.GetAttributeValueOrChildValueByName( "name" ).AsString();
        prefab.rootNode = (UInt32) root;
        const CORE::CDataNode* instances = entry.FindChild( "instances" );
        if ( GUCEF_NULL != instances )
        {
            CORE::CDataNode::const_iterator k = instances->ConstBegin();
            while ( k != instances->ConstEnd() )
            {
                const Int32 node = scene.FindNode( (*k)->GetAttributeValueOrChildValueByName( "node" ).AsString() );
                if ( node >= 0 )
                {
                    ASSETCONVERTER::CAssetPrefabInstance instance;
                    instance.node = (UInt32) node;
                    instance.sourcePrefab = (*k)->GetAttributeValueOrChildValueByName( "sourcePrefab" ).AsString();
                    const CORE::CDataNode* overrides = (*k)->FindChild( "overrides" );
                    if ( GUCEF_NULL != overrides )
                        instance.overrides = *overrides;
                    prefab.instances.push_back( instance );
                }
                ++k;
            }
        }
        prefabs.push_back( prefab );
    }
}

/*-------------------------------------------------------------------------*/

const ASSETCONVERTER::CAssetPrefab*
CPrefabReader::FindWholeAsset( const ASSETCONVERTER::CAssetScene& scene, const TPrefabVector& prefabs )
{GUCEF_TRACE;

    if ( 1 == prefabs.size() && 1 == scene.m_rootNodes.size() && prefabs[ 0 ].rootNode == scene.m_rootNodes[ 0 ] )
        return &prefabs[ 0 ];

    // a level with templates (embedded meshes, baked spline meshes): the asset is the one root that is no template root
    Int32 assetRoot = -1;
    UInt32 assetRoots = 0;
    for ( size_t r=0; r<scene.m_rootNodes.size(); ++r )
        if ( !scene.m_nodes[ scene.m_rootNodes[ r ] ].extras.IsAttribute( "gucefTemplates" ) )
        {
            assetRoot = (Int32) scene.m_rootNodes[ r ];
            ++assetRoots;
        }
    if ( 1 == assetRoots && (size_t) assetRoots != scene.m_rootNodes.size() )
        for ( size_t p=0; p<prefabs.size(); ++p )
            if ( (Int32) prefabs[ p ].rootNode == assetRoot )
                return &prefabs[ p ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
