/*
 *  assetcookerOGRECOMMON: shared by the asset cookers of the Ogre lines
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CIDATAOBJECTCOOKSTEP_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CIDATAOBJECTCOOKSTEP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETDATAOBJECT_H
#include "AssetConverterLib_CAssetDataObject.h"
#define ASSETCONVERTERLIB_CASSETDATAOBJECT_H
#endif /* ASSETCONVERTERLIB_CASSETDATAOBJECT_H ? */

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

class CDataObjectCookContext;

/**
 *  The cook step of one kind of data objects (CAssetDataObject::kind): it writes the files of the engine format of the kind.
 *  A kind without a step is written as the generic container, "<name>.gupassetdata.<codec>" (CDataObjectCook).
 *
 *  Steps are registered with their kind in a CDataObjectCookStepRegistry, which is how the modules that know a kind (input
 *  bindings, behaviour trees, UI layouts, fonts) take part in the cook without the cooker knowing them.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CIDataObjectCookStep
{
    public:

    CIDataObjectCookStep( void );

    virtual ~CIDataObjectCookStep();

    /** The kind of data objects the step cooks ("inputActions", ...) */
    virtual CORE::CString GetKind( void ) const = 0;

    /** The first extension of the files of the step: "<name>.<this>.<codec>" ("gupinput") */
    virtual CORE::CString GetFileExtension( void ) const = 0;

    /**
     *  Cooks one object. The references of its payload carry their cooked names already. The step writes its main file as
     *  'fileName', which is named by the cooker and chosen for the codec of the cook, through context.WriteDocument() or
     *  WriteBytes(); further files of the object are named with context.MakeFileName(). 'references' are the cooked names
     *  of the files the payload names, for the output file records. False when a file cannot be made; the step reports
     *  why through context.GetReport().
     */
    virtual bool Cook( const ASSETCONVERTER::CAssetDataObject& object                   ,
                       const CORE::CString& fileName                                    ,
                       const CORE::CString::StringVector& references                    ,
                       CDataObjectCookContext& context                                  ) = 0;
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

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CIDATAOBJECTCOOKSTEP_H ? */
