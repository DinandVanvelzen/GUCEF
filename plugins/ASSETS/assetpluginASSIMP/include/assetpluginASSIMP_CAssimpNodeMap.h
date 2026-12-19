/*
 *  assetpluginASSIMP: CAssimpNodeMap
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

#ifndef GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPNODEMAP_H
#define GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPNODEMAP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <assimp/scene.h>

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_ASSIMP_MACROS_H
#include "assetpluginASSIMP_macros.h"
#define GUCEF_ASSETPLUGIN_ASSIMP_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_ASSIMP_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ASSIMP {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The nodes of an assimp scene and the index of each in the model: found by the node itself, or by its name (the first
 *  node of that name, as assimp finds nodes by name). Lights, cameras, bones and animation channels name their node.
 */
class GUCEF_ASSETPLUGIN_ASSIMP_EXPORT_CPP CAssimpNodeMap
{
    public:

    CAssimpNodeMap( void );

    ~CAssimpNodeMap();

    void Add( const aiNode* node, UInt32 index );

    /** The index of the node in the model, -1 for a node that is not known */
    Int32 FindByNode( const aiNode* node ) const;

    /** The index in the model of the first node of the name, -1 when there is none */
    Int32 FindByName( const CORE::CString& name ) const;

    private:

    CAssimpNodeMap( const CAssimpNodeMap& src );            /**< not implemented */
    CAssimpNodeMap& operator=( const CAssimpNodeMap& src ); /**< not implemented */

    typedef GUCEF::map< const aiNode*, UInt32 > TNodeIndexMap;
    typedef GUCEF::map< CORE::CString, UInt32 > TNameIndexMap;

    TNodeIndexMap m_byNode;
    TNameIndexMap m_byName;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSIMP */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPNODEMAP_H ? */
