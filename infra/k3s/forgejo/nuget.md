# NuGet registry of Forgejo

CI publishes the native packages of GUCEF modules to the NuGet registry of Forgejo with
`projects/CI/scripts/ci_nuget.sh`, next to the Debian, RPM and Conan packages (see "CI artifacts" in `README.md`). The
registry is part of Forgejo; nothing is installed for it. It uses the same owners, the same package token and the same
retention as the other package types.

## Addresses

| What | URL |
|---|---|
| Service index of an owner | `http://<forgejo>:32001/api/packages/<owner>/nuget/index.json` |
| Push | `PUT http://<forgejo>:32001/api/packages/<owner>/nuget` |
| Push of a symbol package | `PUT http://<forgejo>:32001/api/packages/<owner>/nuget/symbolpackage` |
| Flat container (`PackageBaseAddress/3.0.0`) | `.../nuget/package/<lower case id>/index.json` and `.../<version>/<id>.<version>.nupkg` |
| Registration (`RegistrationsBaseUrl/3.6.0`) | `.../nuget/registration/<lower case id>/index.json` |
| Package sets of the owner | `http://<forgejo>:32001/api/packages/<owner>/generic/gucef-set/<id>/set-nuget.xml`, `latest-nuget` for the newest |

`<forgejo>` and the port come from `config.env` (`FORGEJO_HTTP_PORT`, 32001 by default).

## Owners and retention

| Run | Owner | Kept |
|---|---|---|
| a published branch | the owner of the mirror (`CI_PACKAGE_OWNER`) | until deleted |
| any other ref | `ci-scratch` (`CI_SCRATCH_OWNER`) | 24 hours (`FORGEJO_CI_SCRATCH_RETENTION_HOURS`) |

The CronJob `package-retention` (`package-retention/purge.py`) deletes the packages of every type of the scratch owner by
age, NuGet packages included. A scratch run gives every package the version `0.0.0-scratch<run id>.g<commit>`, a
published run `0.1.<commit time of the last change of the package>`.

## Credentials

The token of the upload account is the repository secret `CI_REGISTRY_TOKEN`, written by `publish-setup.sh` (user
`CI_REGISTRY_USER`). `ci_nuget.sh` reads it as `CI_PACKAGE_TOKEN` (or `CI_PACKAGE_TOKEN_FILE`), puts it into a file only the
runner user can read and hands that file to curl, which sends the headers `X-NuGet-ApiKey` and `Authorization: token`. The
token never appears on a command line. A public owner can be read without a token; other owners need one.

Another NuGet v3 server takes over with the variables `NUGET_FEED_URL` (service index of published branches),
`NUGET_FEED_SCRATCH_URL`, `NUGET_FEED_PUSH_URL`, `NUGET_FEED_TOKEN` / `NUGET_FEED_TOKEN_FILE` and `NUGET_FEED_SET_URL`
(`ci_nuget.sh` documents each).

## Using the feed

With ProjectGenerator, in `PackageFeeds.xml` (`tools/ProjectGenerator/README.md`, "The `nuget` provider"):

    <Feed Name="gucef" Type="nuget" SourceRootVariable="GUCEF_SOURCE_DIR"
          Url="http://<forgejo>:32001/api/packages/<owner>/nuget/index.json"
          SetUrl="$ENVVAR:GUCEF_FEED_SET_URL$" TokenEnvVar="GUCEF_FEED_TOKEN">
      <Require Module="gucefCORE" />
    </Feed>

With `dotnet`, to read the packages or to push one by hand (the token comes from the environment, never from a file in the
repository):

    dotnet nuget add source http://<forgejo>:32001/api/packages/<owner>/nuget/index.json --name gucef \
        --username <user> --password "$GUCEF_FEED_TOKEN" --store-password-in-clear-text
    dotnet nuget push gucefcore.0.1.<time>.nupkg --source gucef --api-key "$GUCEF_FEED_TOKEN"

The registry takes the same version once. Forgejo reads the `.nuspec` of a pushed package and lists it under its package id
and version; the registration resource it serves has no package hash, so ProjectGenerator records the sha256 of the file in
its lock file when it first resolves a package, and checks every later download against it.
