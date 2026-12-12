/*
 *  assetpluginUNREAL: Binds the objects of a level sequence to the nodes of the level that is being converted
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCEBINDER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCEBINDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CIUNREALSEQUENCEBINDER_H
#include "assetpluginUNREAL_CIUnrealSequenceBinder.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CIUNREALSEQUENCEBINDER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CIUNREALSEQUENCEBINDER_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSEQUENCE_H
#include "AssetConverterLib_CAssetSequence.h"
#define ASSETCONVERTERLIB_CASSETSEQUENCE_H
#endif /* ASSETCONVERTERLIB_CASSETSEQUENCE_H ? */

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
 *  The binder of a level conversion. The level converter fills it while it builds the actors: the worlds (persistent level,
 *  sublevels, level instances) by package path, the actors by world and export name, the components by actor node and name (the export
 *  name, or the name of the variable of a Blueprint component). Bindings of a LevelSequenceActor (BindingOverrides) are applied
 *  before the references of the sequence itself. It also reads the PlaybackSettings and the BindingOverrides of a LevelSequenceActor.
 *
 *  STUB: filled in by the sub work package WS22i. Until then BindActor() and BindComponent() return false and the readers read
 *  nothing.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealLevelSequenceBinder : public CIUnrealSequenceBinder
{
    public:

    CUnrealLevelSequenceBinder( void );

    virtual ~CUnrealLevelSequenceBinder();

    /** Registers a world by the package path of its map */
    void AddWorld( const CORE::CString& worldPath );

    /** Registers the node of an actor of a world by the export name of the actor */
    void AddActor( const CORE::CString& worldPath, const CORE::CString& exportName, UInt32 node );

    /** Registers the node of a component of an actor node by the name of the component */
    void AddComponent( UInt32 actorNode, const CORE::CString& componentName, UInt32 node );

    /**
     *  Reads the BindingOverrides of a LevelSequenceActor (binding guid, target actor, whether it replaces the default target) from the
     *  properties of the actor and applies them to the following BindActor() calls. Returns the number of overrides read.
     */
    UInt32 ReadBindingOverrides( const CORE::CDataNode& actorProperties );

    /** Sets the playback settings of the sequence from the PlaybackSettings of a LevelSequenceActor; what the actor does not state keeps the engine default */
    static bool ReadPlaybackSettings( const CORE::CDataNode& actorProperties, ASSETCONVERTER::CAssetSequence& sequence );

    virtual bool BindActor( const CORE::CString& objectPath, GUCEF::vector< UInt32 >& nodes ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool BindComponent( UInt32 actorNode, const CORE::CString& componentName, UInt32& node ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CUnrealLevelSequenceBinder( const CUnrealLevelSequenceBinder& src );            /**< not implemented */
    CUnrealLevelSequenceBinder& operator=( const CUnrealLevelSequenceBinder& src ); /**< not implemented */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCEBINDER_H ? */
