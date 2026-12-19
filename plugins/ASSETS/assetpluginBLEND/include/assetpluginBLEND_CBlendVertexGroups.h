/*
 *  assetpluginBLEND: The vertex groups of a mesh and the weights of its vertices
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDVERTEXGROUPS_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDVERTEXGROUPS_H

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
 *  The vertex groups of a mesh: their names and the weight of every vertex in them. The weights are the MDeformVert
 *  array of the mesh (a custom data layer of the vertices in Blender 2.8 and later, the "dvert" pointer of older
 *  files), the names the vertex group list of the mesh (3.0 and later) or of the object (older files). A group is
 *  numbered as in the file, so the weights of a vertex name the groups by that number.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendVertexGroups
{
    public:

    CBlendVertexGroups( void );

    /** Reads the groups and weights of the mesh ('object' may be an invalid view); false when the mesh has no weights */
    bool Read( const CBlendStructView& mesh, const CBlendStructView& object );

    UInt32 GetGroupCount( void ) const;
    const CORE::CString& GetGroupName( UInt32 group ) const;

    /** The number of the group with the name, -1 when there is none */
    Int32 FindGroup( const CORE::CString& name ) const;

    UInt32 GetVertexCount( void ) const;

    /** The number of influences of a vertex (0 for a vertex outside the mesh) */
    UInt32 GetInfluenceCount( UInt32 vertex ) const;
    UInt32 GetGroupOf( UInt32 vertex, UInt32 influence ) const;
    Float32 GetWeightOf( UInt32 vertex, UInt32 influence ) const;

    /** The weight of the vertex in the group, 0 when it has none */
    Float32 GetWeight( UInt32 vertex, UInt32 group ) const;

    private:

    void ReadNames( const CBlendStructView& mesh, const CBlendStructView& object );
    bool ReadWeights( const CBlendStructView& mesh, UInt32 vertexCount );

    private:

    CORE::CString::StringVector m_names;
    GUCEF::vector< UInt32 > m_offsets;      /**< per vertex the index of its first influence, one more than there are vertices */
    GUCEF::vector< UInt32 > m_groups;
    GUCEF::vector< Float32 > m_weights;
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

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDVERTEXGROUPS_H ? */
