/*
 *  ProjectGen: GUCEF module providing the business logic to generate module/project files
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

#ifndef GUCEF_PROJECTGEN_CNSISINSTALLERGENERATOR_H
#define GUCEF_PROJECTGEN_CNSISINSTALLERGENERATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PROJECTGEN_CIPROJECTGENERATOR_H
#include "gucefProjectGen_CIProjectGenerator.h"
#define GUCEF_PROJECTGEN_CIPROJECTGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CIPROJECTGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_MACROS_H
#include "gucefProjectGen_macros.h"
#define GUCEF_PROJECTGEN_MACROS_H
#endif /* GUCEF_PROJECTGEN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Generates CPack + NSIS multi-component Windows installer projects from the
 *  nsisgen:* parameters in the generator configuration:
 *    <OutputDir>/<id>/CMakeLists.txt
 *    <OutputDir>/<id>/installer-defines.nsh
 *    <OutputDir>/<id>/installer-install.nsh
 *    <OutputDir>/<id>/installer-uninstall.nsh
 *    <OutputDir>/<id>/installer-manifest.json
 *    <OutputDir>/<id>/build-installer.ps1
 *
 *  For Type=addon installers, also generates:
 *    <OutputDir>/<id>/installer-addon-hooks.nsh
 *    <OutputDir>/<id>/scripts/update-<id>-plugins.ps1
 *    <OutputDir>/<id>/scripts/addon-<id>-autoload.txt
 *
 *  Each group installs its executables, required build/link/runtime shared libraries,
 *  config files, module data directories, and optional PowerShell service scripts.
 *  Runtime dependencies marked Optional="true" in ModuleInfo.xml become selectable
 *  plugin checkboxes nested under the group (with cross-plugin DEPENDS wired up),
 *  unless they are also required via build/link or non-optional runtime dependencies,
 *  in which case they are automatically folded into the group's core component.
 *  Additive (Type=addon) installers detect an existing base product install, subtract
 *  the base product's core dependency closure, use a distinct uninstaller binary, and
 *  update the host product's INI files idempotently with an optional auto-load toggle.
 */
class GUCEF_PROJECTGEN_PUBLIC_CPP CNsisInstallerGenerator : public CIProjectGenerator
{
    public:

    CNsisInstallerGenerator( void );

    virtual ~CNsisInstallerGenerator() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetCapabilities( CProjectGeneratorCapabilities& capabilities ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GenerateProject( const CProjectInfo& projectInfo      ,
                                  const CORE::CString& outputDir       ,
                                  bool addGeneratorCompileTimeToOutput ,
                                  const CORE::CValueList& params       ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CNsisInstallerGenerator( const CNsisInstallerGenerator& src );

    CNsisInstallerGenerator& operator=( const CNsisInstallerGenerator& src );

    CProjectGeneratorCapabilities m_capabilities;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_CNSISINSTALLERGENERATOR_H ? */
