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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CPHYSICALMATERIALCOOK_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CPHYSICALMATERIALCOOK_H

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
 *  The cook step of the data objects of the kind "physicalMaterial": the payload is the document that
 *  ASSETCONVERTER::CAssetPhysicalMaterial::Serialize() writes. The step reads it into a CAssetPhysicalMaterial, checks the
 *  values and writes the file "<name>.gupphysmat.<codec>" from it. A payload with a combine mode or a negative value that the
 *  class does not accept is an error of the object.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CPhysicalMaterialCook : public CIDataObjectCookStep
{
    public:

    CPhysicalMaterialCook( void );

    virtual ~CPhysicalMaterialCook();

    virtual CORE::CString GetKind( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetFileExtension( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Cook( const ASSETCONVERTER::CAssetDataObject& object                   ,
                       const CORE::CString& fileName                                    ,
                       const CORE::CString::StringVector& references                    ,
                       CDataObjectCookContext& context                                  ) GUCEF_VIRTUAL_OVERRIDE;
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

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CPHYSICALMATERIALCOOK_H ? */
