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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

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
 *  name, or the name of the variable of a Blueprint component). Bindings of a LevelSequenceActor (BindingOverrides) are read from the
 *  actor and answered by BindOverride(). It also reads the PlaybackSettings of a LevelSequenceActor.
 *
 *  Object paths: "<world package>.<world>:PersistentLevel.<Actor>", "PersistentLevel.<Actor>" (the persistent world, the first one added)
 *  or the plain name of the actor; "UEDPIE_<n>_" prefixes of play in editor sessions are ignored. An actor that was added more than once
 *  (a level instance placed several times) binds to every node. A component that was not registered is searched by its name below the
 *  node of the actor when the scene is set.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealLevelSequenceBinder : public CIUnrealSequenceBinder
{
    public:

    CUnrealLevelSequenceBinder( void );

    virtual ~CUnrealLevelSequenceBinder();

    /** The scene whose nodes are bound: components that are not registered are looked up by name below the actor node */
    void SetScene( const ASSETCONVERTER::CAssetScene* scene );

    /** Registers a world by the package path of its map; the first one is the persistent world that relative paths refer to */
    void AddWorld( const CORE::CString& worldPath );

    /** Registers the node of an actor of a world by the export name of the actor */
    void AddActor( const CORE::CString& worldPath, const CORE::CString& exportName, UInt32 node );

    /** Registers the node of a component of an actor node by the name of the component */
    void AddComponent( UInt32 actorNode, const CORE::CString& componentName, UInt32 node );

    /**
     *  Reads the BindingOverrides of a LevelSequenceActor (binding guid, target actor, whether it replaces the default target). The
     *  properties are those of the BindingOverrides object, or of the actor when it holds BindingOverrides/BindingData itself; the package
     *  names the target objects that lie in it. Returns the number of overrides read.
     */
    UInt32 ReadBindingOverrides( const CORE::CDataNode& overrideProperties, const CUnrealPackage& package );

    /** Sets the playback settings of the sequence from the PlaybackSettings of a LevelSequenceActor; what the actor does not state keeps the engine default. False when the actor states none */
    static bool ReadPlaybackSettings( const CORE::CDataNode& actorProperties, ASSETCONVERTER::CAssetSequence& sequence );

    /** The path of the world package of an object path ("" for a relative path) */
    static CORE::CString WorldPackageOf( const CORE::CString& objectPath );

    /** The name of the actor of an object path, "UEDPIE_<n>_" prefixes removed */
    static CORE::CString ActorNameOf( const CORE::CString& objectPath );

    virtual bool BindActor( const CORE::CString& objectPath, GUCEF::vector< UInt32 >& nodes ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool BindComponent( UInt32 actorNode, const CORE::CString& componentName, UInt32& node ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool BindOverride( const CORE::CString& bindingGuid, GUCEF::vector< UInt32 >& nodes, bool& replacesDefault ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CUnrealLevelSequenceBinder( const CUnrealLevelSequenceBinder& src );            /**< not implemented */
    CUnrealLevelSequenceBinder& operator=( const CUnrealLevelSequenceBinder& src ); /**< not implemented */

    class SOverride
    {
        public:

        CORE::CString bindingGuid;
        CORE::CString objectPath;
        bool replacesDefault;
        SOverride( void ) : bindingGuid(), objectPath(), replacesDefault( false ) {}
    };

    typedef GUCEF::vector< UInt32 > TNodeVector;
    typedef GUCEF::map< CORE::CString, TNodeVector > TActorMap;
    typedef GUCEF::map< CORE::CString, TActorMap > TWorldMap;
    typedef GUCEF::map< CORE::CString, UInt32 > TComponentMap;
    typedef GUCEF::map< UInt32, TComponentMap > TComponentsOfActorMap;

    const ASSETCONVERTER::CAssetScene* m_scene;
    CORE::CString m_persistentWorld;
    TWorldMap m_worlds;
    TComponentsOfActorMap m_components;
    GUCEF::vector< SOverride > m_overrides;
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
