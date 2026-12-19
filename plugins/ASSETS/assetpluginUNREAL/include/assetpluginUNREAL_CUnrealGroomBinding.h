/*
 *  assetpluginUNREAL: the settings of a groom binding asset (GroomBindingAsset)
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMBINDING_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMBINDING_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What a GroomBindingAsset says: the groom it binds, the skeletal mesh the groom was made on (source) and the one it
 *  is bound to (target), the LODs of those meshes that are used and per hair group the number of render and guide roots.
 *  The binding data itself (root triangles and barycentrics) is derived data the engine computes; the packages hold
 *  none of it, so the converter computes the binding (CHairRootBinder).
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealGroomBinding
{
    public:

    typedef GUCEF::vector< Int32 > TInt32Vector;

    CUnrealGroomBinding( void );

    /** Reads the properties of the binding export; false with the reason in 'error' */
    bool Read( CUnrealPackage& package, UInt32 exportIndex, CORE::CString& error );

    /** The name of the binding asset */
    const CORE::CString& GetName( void ) const;

    /** Object paths ("/Pkg/Path.Asset") of the groom, the source and the target skeletal mesh; empty when not set */
    const CORE::CString& GetGroom( void ) const;
    const CORE::CString& GetSourceSkeletalMesh( void ) const;
    const CORE::CString& GetTargetSkeletalMesh( void ) const;

    Int32 GetSourceMeshLod( void ) const;
    Int32 GetTargetMeshMinLod( void ) const;

    /** Per hair group: the number of render roots and of guide (simulation) roots the binding was made for */
    const TInt32Vector& GetRenderRootCounts( void ) const;
    const TInt32Vector& GetGuideRootCounts( void ) const;

    private:

    CORE::CString m_name;
    CORE::CString m_groom;
    CORE::CString m_sourceSkeletalMesh;
    CORE::CString m_targetSkeletalMesh;
    Int32 m_sourceMeshLod;
    Int32 m_targetMeshMinLod;
    TInt32Vector m_renderRootCounts;
    TInt32Vector m_guideRootCounts;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMBINDING_H ? */
