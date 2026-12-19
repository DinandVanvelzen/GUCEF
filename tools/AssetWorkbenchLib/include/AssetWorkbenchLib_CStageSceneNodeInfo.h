/*
 *  AssetWorkbenchLib: one node of the tree of a scene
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

#ifndef ASSETWORKBENCHLIB_CSTAGESCENENODEINFO_H
#define ASSETWORKBENCHLIB_CSTAGESCENENODEINFO_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATH_CTTRANSFORM3D_H
#include "gucefMATH_CTTransform3D.h"
#define GUCEF_MATH_CTTRANSFORM3D_H
#endif /* GUCEF_MATH_CTTRANSFORM3D_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGESCENEOBJECTINFO_H
#include "AssetWorkbenchLib_CStageSceneObjectInfo.h"
#define ASSETWORKBENCHLIB_CSTAGESCENEOBJECTINFO_H
#endif /* ASSETWORKBENCHLIB_CSTAGESCENEOBJECTINFO_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** One node of the tree of a scene: its id, the id of its parent, its name, its transform relative to the parent and its objects */
class ASSETWORKBENCHLIB_PUBLIC_CPP CStageSceneNodeInfo
{
    public:

    enum EIds
    {
        NoNodeId = 0xFFFFFFFF   /**< the parent id of a node that has no parent; also the id of a node that is not there */
    };

    typedef GUCEF::vector< CStageSceneObjectInfo > TObjectVector;

    /** No id, no parent, no name, the identity transform and no objects */
    CStageSceneNodeInfo( void );

    UInt32 GetId( void ) const;
    void SetId( UInt32 id );

    UInt32 GetParentId( void ) const;
    void SetParentId( UInt32 parentId );

    const CORE::CString& GetName( void ) const;
    void SetName( const CORE::CString& name );

    const MATH::CTTransform3D< Float32 >& GetLocalTransform( void ) const;
    void SetLocalTransform( const MATH::CTTransform3D< Float32 >& transform );

    void AddObject( const CStageSceneObjectInfo& object );

    const TObjectVector& GetObjects( void ) const;

    bool operator==( const CStageSceneNodeInfo& other ) const;
    bool operator!=( const CStageSceneNodeInfo& other ) const;

    private:

    UInt32 m_id;
    UInt32 m_parentId;
    CORE::CString m_name;
    MATH::CTTransform3D< Float32 > m_localTransform;
    TObjectVector m_objects;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSTAGESCENENODEINFO_H ? */
