/*
 *  AssetConverterLib: what a reduction of a mesh knows beyond the mesh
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

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYGUIDE_H
#define ASSETCONVERTERLIB_CMESHSIMPLIFYGUIDE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_ETYPES_H
#include "gucefCORE_ETypes.h"
#define GUCEF_CORE_ETYPES_H
#endif /* GUCEF_CORE_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What the maker of a reduction knows of its use; without a guide CMeshSimplifier goes by the mesh alone */
class ASSETCONVERTERLIB_PUBLIC_CPP CMeshSimplifyGuide
{
    public:

    typedef GUCEF::vector< UInt8 > TFlagVector;
    typedef GUCEF::vector< TFlagVector > TVertexFlagsVector;

    /** Per submesh per vertex, not 0 for a vertex that is harder to remove than others: outlines, important parts. Empty for none, also per submesh */
    TVertexFlagsVector m_isImportant;

    /**
     *  The mesh gets a new texture layout with textures baked from its source. The texture coordinates go then: their seams hold no edge and their
     *  stretch costs nothing, normals count little, as a normal map brings them back, and the vertices move to where they fit the source
     *  best. What a moved vertex carries is that of the place of the source next to it. Not with a largest deviation.
     */
    bool m_isLaidOutAgain;

    CMeshSimplifyGuide( void );

    ~CMeshSimplifyGuide();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYGUIDE_H ? */
