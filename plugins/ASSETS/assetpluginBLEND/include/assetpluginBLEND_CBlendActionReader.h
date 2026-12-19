/*
 *  assetpluginBLEND: Reads the actions and NLA strips of the objects of a file as animation clips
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDACTIONREADER_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDACTIONREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDFILE_H
#include "assetpluginBLEND_CBlendFile.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDFILE_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDFILE_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#include "assetpluginBLEND_CBlendStructView.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDARMATUREREADER_H
#include "assetpluginBLEND_CBlendArmatureReader.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDARMATUREREADER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDARMATUREREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDCLIPBUILDER_H
#include "assetpluginBLEND_CBlendClipBuilder.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDCLIPBUILDER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDCLIPBUILDER_H ? */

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
 *  Reads the animation of the objects of a file as clips. The animation data of an object holds its action and its NLA
 *  strips; the animation data of the shape keys of a mesh holds the action that animates the key values. The curves of
 *  an action name what they drive: "location", "rotation_euler", "rotation_quaternion", "rotation_axis_angle" and
 *  "scale" of the object, the same properties of a pose bone ("pose.bones[\"Arm\"].location") and the value of a shape
 *  key ("key_blocks[\"Smile\"].value"). One clip per action that an object plays and per NLA strip that shows an action;
 *  an action that no object plays (it has a fake user, or is a stored pose or cycle) becomes a clip as well when its
 *  curves name the bones of an armature of the file, the shape keys of a mesh, or when the identifier of its slot names an
 *  object. What is left over is reported.
 *
 *  A bone is a node, so a bone curve drives the node of the bone; the properties of a bone are relative to its rest pose,
 *  which is the local transform of its node, so the animated values are the rest pose composed with them. The time of a clip
 *  is in seconds from its first key, at the frame rate of the scene.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendActionReader
{
    public:

    CBlendActionReader( ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, const CBlendArmatureReader& armatures, Float32 frameRate );

    /**
     *  Registers an exported object: its node, the armature (index in the armature reader) when it is an armature object,
     *  -1 otherwise, and the mesh data when it is a mesh (its shape keys are animated through it).
     */
    void AddObject( const CBlendStructView& object, UInt32 node, Int32 armature, const CBlendStructView& meshData );

    /** Reads the animation of the registered objects and of the actions of the files that no object plays; the number of clips added */
    UInt32 Read( const GUCEF::vector< CBlendFile* >& files );

    private:

    CBlendActionReader( const CBlendActionReader& src );                /**< not implemented */
    CBlendActionReader& operator=( const CBlendActionReader& src );     /**< not implemented */

    typedef GUCEF::vector< UInt32 > TIndexVector;
    typedef GUCEF::map< CORE::CString, UInt32 > TCountMap;

    class CEntry
    {
        public:

        CEntry( const CBlendStructView& object, UInt32 node, Int32 armature, const CBlendStructView& key );

        const CBlendStructView& GetObject( void ) const;
        UInt32 GetNode( void ) const;
        Int32 GetArmature( void ) const;
        const CBlendStructView& GetKey( void ) const;
        const CORE::CString& GetObjectName( void ) const;
        const CORE::CString& GetKeyName( void ) const;

        private:

        CBlendStructView m_object;
        UInt32 m_node;
        Int32 m_armature;
        CBlendStructView m_key;
        CORE::CString m_objectName;
        CORE::CString m_keyName;
    };

    CORE::CString KeyOf( const CBlendStructView& action, Int64 slot ) const;
    CORE::CString UniqueName( const CORE::CString& name );
    void ReadAnimData( const CBlendStructView& animData, Int32 transformOwner, const TIndexVector& weightOwners );
    void AddAction( const CBlendStructView& action, Int64 slot, Int32 transformOwner, const TIndexVector& weightOwners, const CBlendClipBuilder::CTimeMap& timeMap, const CORE::CString& nameHint );
    void ReadUnassigned( const GUCEF::vector< CBlendFile* >& files );
    void RouteCurves( CBlendClipBuilder& builder, const CBlendStructView::TViewVector& views, Int32 transformOwner, const TIndexVector& weightOwners, const CORE::CString& clipName );
    Int32 MakeObjectTarget( CBlendClipBuilder& builder, const CEntry& entry ) const;
    Int32 MakeBoneTarget( CBlendClipBuilder& builder, const CEntry& entry, UInt32 bone, const CBlendStructView& poseChannel ) const;

    private:

    ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    const CBlendArmatureReader& m_armatures;
    Float32 m_frameRate;
    GUCEF::vector< CEntry > m_entries;
    TCountMap m_played;                 /**< the actions (with their slot) that were turned into clips */
    TCountMap m_names;                  /**< the clip names that are taken */
    UInt32 m_clipCount;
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

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDACTIONREADER_H ? */
