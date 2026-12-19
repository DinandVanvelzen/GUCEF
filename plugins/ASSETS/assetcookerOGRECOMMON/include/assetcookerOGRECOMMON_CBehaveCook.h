/*
 *  assetcookerOGRECOMMON: GUCEF asset converter plugin: the cook step of behavior trees, blackboards and environment queries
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CBEHAVECOOK_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CBEHAVECOOK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CIDATAOBJECTCOOKSTEP_H
#include "assetcookerOGRECOMMON_CIDataObjectCookStep.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CIDATAOBJECTCOOKSTEP_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CIDATAOBJECTCOOKSTEP_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKCONTEXT_H
#include "assetcookerOGRECOMMON_CDataObjectCookContext.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKCONTEXT_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKCONTEXT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The cook step of the data objects of the kinds "behaviorTree", "blackboard" and "envQuery": the payload is the document of
 *  gucefBEHAVETREE of the kind. The step loads it into the definition class of the kind (BEHAVETREE::CBehaviorTreeDefinition,
 *  CBlackboardDefinition, CEnvQueryDefinition), checks that it is valid and writes the file "<name>.gupbt.<codec>",
 *  "<name>.gupbb.<codec>" or "<name>.gupeqs.<codec>" from the definition (SaveConfig()), so the file is what the runtime reads.
 *  A payload that is no document of the kind, or a definition that is not valid, is an error of the object.
 *
 *  One object of the class cooks one kind: the plugin registers one for each of the three kinds.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CBehaveCook : public CIDataObjectCookStep
{
    public:

    /** @param kind one of CAssetDataObject::KindBehaviorTree, KindBlackboard, KindEnvQuery */
    explicit CBehaveCook( const CORE::CString& kind );

    virtual ~CBehaveCook();

    virtual CORE::CString GetKind( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetFileExtension( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Cook( const ASSETCONVERTER::CAssetDataObject& object                   ,
                       const CORE::CString& fileName                                    ,
                       const CORE::CString::StringVector& references                    ,
                       CDataObjectCookContext& context                                  ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CBehaveCook( const CBehaveCook& src );              /**< not implemented */
    CBehaveCook& operator=( const CBehaveCook& src );   /**< not implemented */

    private:

    CORE::CString m_kind;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CBEHAVECOOK_H ? */
