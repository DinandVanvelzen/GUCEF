# gucefDEVICECONTROL

Control of devices such as speakers, lights and switches through backend plugins: a device registry with typed capabilities, commands with progress, an access policy per caller, a watchdog over the backends and tools for agents.

## Main classes

`CDeviceRegistry`, `CIDevice`, `CICapability`; `CDeviceBackendBase`, `CDeviceControlPluginManager`; `CDeviceAccess`, `CConfigurableDeviceAccessPolicy`; `CDeviceCommand`; `CDeviceMcpTools`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefCOM.
- Used by: devicecontrolpluginHOMEASSISTANT, devicecontrolpluginRUSSOUND, devicecontrolpluginWIIM, gucefMcpDevices; also the test application(s) gucefDEVICECONTROL_TestApp, gucefMcpDevices_TestApp.
