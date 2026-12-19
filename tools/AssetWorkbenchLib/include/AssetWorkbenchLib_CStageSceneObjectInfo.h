/*
 *  AssetWorkbenchLib: what a scene file attaches to a node of its tree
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

#ifndef ASSETWORKBENCHLIB_CSTAGESCENEOBJECTINFO_H
#define ASSETWORKBENCHLIB_CSTAGESCENEOBJECTINFO_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

/** One object attached to a node of a scene: the kind, the names and, for something that is drawn from a mesh, the mesh and the materials */
class ASSETWORKBENCHLIB_PUBLIC_CPP CStageSceneObjectInfo
{
    public:

    enum EKind
    {
        KIND_OTHER = 0      ,
        KIND_ENTITY         ,   /**< a mesh with the materials of its sub meshes */
        KIND_ITEM           ,   /**< the same, of a line that calls it an item */
        KIND_LIGHT          ,
        KIND_CAMERA         ,
        KIND_PARTICLESYSTEM
    };

    CStageSceneObjectInfo( void );

    EKind GetKind( void ) const;
    void SetKind( EKind kind );

    const CORE::CString& GetName( void ) const;
    void SetName( const CORE::CString& name );

    const CORE::CString& GetMeshName( void ) const;
    void SetMeshName( const CORE::CString& meshName );

    const CORE::CString::StringVector& GetMaterialNames( void ) const;
    void SetMaterialNames( const CORE::CString::StringVector& materialNames );

    bool operator==( const CStageSceneObjectInfo& other ) const;
    bool operator!=( const CStageSceneObjectInfo& other ) const;

    private:

    EKind m_kind;
    CORE::CString m_name;
    CORE::CString m_meshName;
    CORE::CString::StringVector m_materialNames;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSTAGESCENEOBJECTINFO_H ? */
