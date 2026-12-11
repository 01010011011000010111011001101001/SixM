# SixM Server source snapshot · Alpha 50

Three separate Go 1.25 modules:

| Directory | Entry point | Scope |
| --- | --- | --- |
| `production/` | `./cmd/sixm-hosted-relay` | Main London profile-car release baseline. |
| `garage/` | `./cmd/sixm-london-garage` | London stationary Garage canary with either-player access, Alpha 50. |
| `sweep/` | `./cmd/sixm-solo-sweep` | Separate solo-sweep lab used by the canary front end; this is not the main London traffic policy. |

Run tests and build from the relevant module, for example:

```sh
cd garage
go test -race ./...
go build ./cmd/sixm-london-garage
```

Repeat from `production` and `sweep` with their respective commands, or run `./test-local.sh` from this directory. Test fixtures use local listeners; nothing is sent to the London services.

## Runtime configuration

- **Main relay:** `PORT` defaults to 8080. For persistent RP state set `POSTGRES_URI` to a private PostgreSQL instance and configure `SIXM_NAMED_SERVER_PASSWORD` out of band. `SIXM_PROFILE_CAR_OWNERSHIP=1` requires both. Use a test database when developing.
- **Garage canary:** supply your own strong random password's lowercase SHA-256 verifier as `SIXM_GARAGE_PASSWORD_SHA256`. Without it the Garage route stays disabled. This snapshot externalizes the deployment-specific verifier; the deployed canary is unchanged.
- **Optional solo sweep:** set a separate high-entropy `SIXM_SWEEP_TEST_PASSWORD` and use `SIXM_SWEEP_BINARY` to point at the compiled sweep executable, or package both with the canary Dockerfile. Sweep binds loopback port 8081 and the canary proxies the documented sweep routes. Do not reuse a production credential for a canary.

This community copy removes internal endpoints and externally hosted smoke targets. No live values, service data, game files or binaries are included. Supply credentials via a secret manager or local process environment, not Git. The Dockerfile inputs can be assembled from this directory:

```sh
tar -czf sixm-hosted-source.tar.gz -C production .
docker build -f Dockerfile.production .
tar -czf relay-source.tar.gz garage sweep
docker build -f Dockerfile.canary .
```
