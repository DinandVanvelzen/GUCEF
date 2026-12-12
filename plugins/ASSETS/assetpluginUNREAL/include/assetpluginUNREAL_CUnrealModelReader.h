/*
 *  assetpluginUNREAL: Reads the BSP model of a level and its model components from an editor package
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODELREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODELREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODEL_H
#include "assetpluginUNREAL_CUnrealModel.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODEL_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODEL_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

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
 *  Reads a Model export (the UModel native data after its tagged properties: bounds, vectors, points, nodes, surfaces, vertex
 *  pool, vertex buffer in both layouts) and the native data of a ModelComponent export (its elements with their MapBuildDataId and
 *  nodes). A layout that is not known fails the read with an error that names it.
 *
 *  STUB: filled in by the sub work package WS22b. Until then Read() and ReadComponent() fail with an error that says "not
 *  implemented yet" and leave the output as it was.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealModelReader
{
    public:

    CUnrealModelReader( void );

    /** The export index of the Model that the Level export names (the level model, not a brush or volume model); -1 when the level has none */
    static Int32 FindLevelModel( CUnrealPackage& package, UInt32 levelExport );

    bool Read( CUnrealPackage& package, UInt32 modelExport, CUnrealModel& out );

    /** Reads the native data of a ModelComponent export; false for that component only when its light maps are stored inline (a note says so) */
    bool ReadComponent( CUnrealPackage& package, UInt32 modelComponentExport, CUnrealModel::SComponent& out );

    const CORE::CString& GetError( void ) const;

    const CORE::CString::StringVector& GetNotes( void ) const;

    private:

    CUnrealModelReader( const CUnrealModelReader& src );            /**< not implemented */
    CUnrealModelReader& operator=( const CUnrealModelReader& src ); /**< not implemented */

    CORE::CString m_error;
    CORE::CString::StringVector m_notes;
};

/*-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODELREADER_H ? */
