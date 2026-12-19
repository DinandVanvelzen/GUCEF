/*
 *  AssetWorkbenchLib: the colours of the vertices of the sub meshes of a model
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

#ifndef ASSETWORKBENCHLIB_CSTAGEVERTEXCOLOURS_H
#define ASSETWORKBENCHLIB_CSTAGEVERTEXCOLOURS_H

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

/** An RGBA colour per vertex per sub mesh, as the weight displays hand them to a stage model */
class ASSETWORKBENCHLIB_PUBLIC_CPP CStageVertexColours
{
    public:

    typedef GUCEF::vector< Float32 > TColourVector;

    CStageVertexColours( void );

    void Clear( void );

    /** Makes room for this many sub meshes; the colours of the ones that stay are kept */
    void SetSubMeshCount( UInt32 count );

    UInt32 GetSubMeshCount( void ) const;

    /** Four values (red, green, blue, alpha) per vertex of a sub mesh; false for a sub mesh that is not there or a size that is not a multiple of four */
    bool SetColours( UInt32 subMeshIndex, const TColourVector& rgba );

    /** The colours of a sub mesh; NULL for a sub mesh that is not there */
    const TColourVector* GetColours( UInt32 subMeshIndex ) const;

    /** The vertices a sub mesh has colours for */
    UInt32 GetVertexCount( UInt32 subMeshIndex ) const;

    bool operator==( const CStageVertexColours& other ) const;
    bool operator!=( const CStageVertexColours& other ) const;

    private:

    typedef GUCEF::vector< TColourVector > TSubMeshVector;

    TSubMeshVector m_subMeshes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSTAGEVERTEXCOLOURS_H ? */
