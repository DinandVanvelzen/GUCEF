/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CANIMATIONJSONCODEC_H
#define GUCEF_ANIMATION_CANIMATIONJSONCODEC_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROFILE_H
#include "gucefANIMATION_CRigProfile.h"
#define GUCEF_ANIMATION_CRIGPROFILE_H
#endif /* GUCEF_ANIMATION_CRIGPROFILE_H ? */

#ifndef GUCEF_ANIMATION_CRIGALIASTABLE_H
#include "gucefANIMATION_CRigAliasTable.h"
#define GUCEF_ANIMATION_CRIGALIASTABLE_H
#endif /* GUCEF_ANIMATION_CRIGALIASTABLE_H ? */

#ifndef GUCEF_ANIMATION_CRIGSYNONYMTABLE_H
#include "gucefANIMATION_CRigSynonymTable.h"
#define GUCEF_ANIMATION_CRIGSYNONYMTABLE_H
#endif /* GUCEF_ANIMATION_CRIGSYNONYMTABLE_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPING_H
#include "gucefANIMATION_CRigMapping.h"
#define GUCEF_ANIMATION_CRIGMAPPING_H
#endif /* GUCEF_ANIMATION_CRIGMAPPING_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#include "gucefANIMATION_CAnimationGraphDefinition.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CBONEMASKDEFINITION_H
#include "gucefANIMATION_CBoneMaskDefinition.h"
#define GUCEF_ANIMATION_CBONEMASKDEFINITION_H
#endif /* GUCEF_ANIMATION_CBONEMASKDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CSOCKETSET_H
#include "gucefANIMATION_CSocketSet.h"
#define GUCEF_ANIMATION_CSOCKETSET_H
#endif /* GUCEF_ANIMATION_CSOCKETSET_H ? */

#ifndef GUCEF_ANIMATION_CIKRIGDEFINITION_H
#include "gucefANIMATION_CIkRigDefinition.h"
#define GUCEF_ANIMATION_CIKRIGDEFINITION_H
#endif /* GUCEF_ANIMATION_CIKRIGDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRETARGETERDEFINITION_H
#include "gucefANIMATION_CRetargeterDefinition.h"
#define GUCEF_ANIMATION_CRETARGETERDEFINITION_H
#endif /* GUCEF_ANIMATION_CRETARGETERDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROGRAMDEFINITION_H
#include "gucefANIMATION_CRigProgramDefinition.h"
#define GUCEF_ANIMATION_CRIGPROGRAMDEFINITION_H
#endif /* GUCEF_ANIMATION_CRIGPROGRAMDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONTAGVOCABULARY_H
#include "gucefANIMATION_CAnimationTagVocabulary.h"
#define GUCEF_ANIMATION_CANIMATIONTAGVOCABULARY_H
#endif /* GUCEF_ANIMATION_CANIMATIONTAGVOCABULARY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The JSON form of the animation definitions: skeletons (.gucskel.json), clips (.gucanim.json), rig profiles
 *  (.rigprofile.json), alias and synonym tables (.rigaliases.json, .rigsynonyms.json), rig mappings (.rigmap.json)
 *  bone masks (.bonemask.json), tag vocabularies (.tags.json), socket sets (.sockets.json), IK rigs (.ikrig.json),
 *  retargeters (.retargeter.json) and rig programs (.rigprogram.json). The definitions map themselves onto a
 *  DataNode tree; the text is made and parsed by the data store codec "json" of gucefCORE, which an application gets
 *  by loading the plugin dstorepluginJSONPARSER. The data goes through CIOAccess, as handed out by the VFS.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationJsonCodec
{
    public:

    /** The type name of the data store codec that is used */
    static const char* const DataStoreCodecType;

    /** The file extension of a skeleton, without a leading dot */
    static const char* const SkeletonFileExtension;

    /** The file extension of a clip, without a leading dot */
    static const char* const ClipFileExtension;

    static const char* const RigProfileFileExtension;       /**< "rigprofile.json" */
    static const char* const RigAliasFileExtension;         /**< "rigaliases.json" */
    static const char* const RigSynonymFileExtension;       /**< "rigsynonyms.json" */
    static const char* const RigMappingFileExtension;       /**< "rigmap.json" */
    static const char* const BoneMaskFileExtension;         /**< "bonemask.json" */
    static const char* const GraphFileExtension;            /**< "animgraph.json" */
    static const char* const TagVocabularyFileExtension;    /**< "tags.json" */
    static const char* const SocketSetFileExtension;        /**< "sockets.json" */
    static const char* const IkRigFileExtension;            /**< "ikrig.json" */
    static const char* const RetargeterFileExtension;       /**< "retargeter.json" */
    static const char* const RigProgramFileExtension;       /**< "rigprogram.json" */

    CAnimationJsonCodec( void );

    /**
     *  Whether data looks like a JSON document of a format: it starts with '{' and has a member "format" with that
     *  value. Looks at the given bytes only, so it is a way to pick a codec, not a check of the data.
     */
    static bool IsDocumentOfFormat( const void* data, UInt32 size, const char* format );

    /** True when the data store codec for JSON is registered */
    static bool IsAvailable( void );

    /** Writes the skeleton as JSON text at the current position of 'out' */
    bool WriteSkeleton( const CSkeletonDefinition& skeleton, CORE::CIOAccess& out ) const;

    /** Reads a skeleton from JSON text. False, leaving 'skeleton' unchanged, when the data is not a valid skeleton */
    bool ReadSkeleton( CORE::CIOAccess& in, CSkeletonDefinition& skeleton ) const;

    /** Writes the clip as JSON text at the current position of 'out' */
    bool WriteClip( const CAnimationClip& clip, CORE::CIOAccess& out ) const;

    /** Reads a clip from JSON text. False, leaving 'clip' unchanged, when the data is not a valid clip */
    bool ReadClip( CORE::CIOAccess& in, CAnimationClip& clip ) const;

    bool WriteRigProfile( const CRigProfile& profile, CORE::CIOAccess& out ) const;

    /** False, leaving 'profile' unchanged, when the data is not a valid rig profile */
    bool ReadRigProfile( CORE::CIOAccess& in, CRigProfile& profile ) const;

    bool WriteRigAliasTable( const CRigAliasTable& table, CORE::CIOAccess& out ) const;

    /** False, leaving 'table' unchanged, when the data is not a valid alias table */
    bool ReadRigAliasTable( CORE::CIOAccess& in, CRigAliasTable& table ) const;

    bool WriteRigSynonymTable( const CRigSynonymTable& table, CORE::CIOAccess& out ) const;

    /** False, leaving 'table' unchanged, when the data is not a valid synonym table */
    bool ReadRigSynonymTable( CORE::CIOAccess& in, CRigSynonymTable& table ) const;

    bool WriteRigMapping( const CRigMapping& mapping, CORE::CIOAccess& out ) const;

    /** False, leaving 'mapping' unchanged, when the data is not a valid rig mapping */
    bool ReadRigMapping( CORE::CIOAccess& in, CRigMapping& mapping ) const;

    bool WriteBoneMask( const CBoneMaskDefinition& mask, CORE::CIOAccess& out ) const;

    /** False, leaving 'mask' unchanged, when the data is not a valid bone mask */
    bool ReadBoneMask( CORE::CIOAccess& in, CBoneMaskDefinition& mask ) const;

    bool WriteTagVocabulary( const CAnimationTagVocabulary& vocabulary, CORE::CIOAccess& out ) const;

    /** False, leaving 'vocabulary' unchanged, when the data is not a valid tag vocabulary */
    bool ReadTagVocabulary( CORE::CIOAccess& in, CAnimationTagVocabulary& vocabulary ) const;

    bool WriteSocketSet( const CSocketSet& sockets, CORE::CIOAccess& out ) const;

    /** False, leaving 'sockets' unchanged, when the data is not a valid socket set */
    bool ReadSocketSet( CORE::CIOAccess& in, CSocketSet& sockets ) const;

    bool WriteIkRig( const CIkRigDefinition& rig, CORE::CIOAccess& out ) const;

    /** False, leaving 'rig' unchanged, when the data is not a valid IK rig */
    bool ReadIkRig( CORE::CIOAccess& in, CIkRigDefinition& rig ) const;

    bool WriteRetargeter( const CRetargeterDefinition& retargeter, CORE::CIOAccess& out ) const;

    /** False, leaving 'retargeter' unchanged, when the data is not a valid retargeter */
    bool ReadRetargeter( CORE::CIOAccess& in, CRetargeterDefinition& retargeter ) const;

    bool WriteRigProgram( const CRigProgramDefinition& program, CORE::CIOAccess& out ) const;

    /** False, leaving 'program' unchanged, when the data is not a valid rig program */
    bool ReadRigProgram( CORE::CIOAccess& in, CRigProgramDefinition& program ) const;

    bool WriteGraph( const CAnimationGraphDefinition& graph, CORE::CIOAccess& out ) const;

    /**
     *  False, leaving 'graph' unchanged, when the data is not a valid graph; the problem, with the path of the node,
     *  is logged and given in 'problem' when asked
     */
    bool ReadGraph( CORE::CIOAccess& in, CAnimationGraphDefinition& graph, CORE::CString* problem = GUCEF_NULL ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONJSONCODEC_H ? */
