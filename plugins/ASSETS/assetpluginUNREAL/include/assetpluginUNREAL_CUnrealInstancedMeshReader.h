/*
 *  assetpluginUNREAL: Reads the per-instance transforms of an instanced static mesh component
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALINSTANCEDMESHREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALINSTANCEDMESHREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads the native data of an InstancedStaticMeshComponent or HierarchicalInstancedStaticMeshComponent export: the instance
 *  transforms (FMatrix, 16 values, row major, or 4x3 packed forms). Used for the instanced meshes of levels and of Blueprint templates.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealInstancedMeshReader
{
    public:

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SInstance
    {
        public:

        Float64 translation[ 3 ];
        Float64 rotation[ 4 ];          /**< quaternion x, y, z, w */
        Float64 scale[ 3 ];

        SInstance( void );
    };

    typedef GUCEF::vector< SInstance > TInstanceVector;

    /** The per-instance transforms of the export; 'hasData' is false when the export holds none (an archetype) */
    static bool Read( CUnrealPackage& package, UInt32 exportIndex, TInstanceVector& instances, bool& hasData, UInt32& customDataFloats, CORE::CString& error );

    /** The transform of an FMatrix (row major, 16 values) */
    static void MatrixToTransform( const Float64 m[ 16 ], SInstance& out );

    private:
    CUnrealInstancedMeshReader( void );     /**< only static members */
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALINSTANCEDMESHREADER_H ? */
