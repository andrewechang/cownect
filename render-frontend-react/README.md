
## `render-frontend-react/README.md`

```markdown
# CowNect React Frontend

This folder contains the React web application for the CowNect cattle-monitoring dashboard. <br>
The frontend displays collar locations, connection status, sensor readings, telemetry history, and map trails. <br>

## Deployment

This application is deployed as a web service on Render. <br>
Render can automatically build and deploy the frontend whenever new code is pushed to the connected GitHub repository. <br>

The production deployment should use the `render-frontend-react` folder as its root directory. <br>

## Features

The dashboard provides the following functionality: <br>

- Displays the total number of cattle currently represented in the database. <br>
- Shows which collars have transmitted recently. <br>
- Displays collar locations on an interactive Leaflet map. <br>
- Automatically fits the map to available collar positions. <br>
- Zooms in on a collar when it is selected. <br>
- Shows a movement trail using historical GPS readings. <br>
- Displays the latest temperature and telemetry values for a selected collar. <br>
- Refreshes readings from the backend approximately every 10 seconds. <br>
- Shows whether a collar is active based on recent database transmissions. <br>
- Provides a manual refresh button. <br>

A collar is considered active when its most recent database reading was received within the last 10 minutes. <br>

## Main Technologies

The frontend uses: <br>

- React for the user interface. <br>
- Vite for development and production builds. <br>
- React Leaflet and Leaflet for the interactive map. <br>
- OpenStreetMap tiles for map imagery. <br>
- The CowNect FastAPI backend for telemetry data. <br>

## Important Files

### `src/App.jsx`

Contains the primary dashboard layout, sidebar, collar selection logic, summary cards, telemetry display, and history loading behavior. <br>

### `src/components/cowMap.jsx`

Creates the Leaflet map, collar markers, map trails, automatic map fitting, and zoom behavior when a collar is selected. <br>

### `src/components/TelemetryDetails.jsx`

Displays detailed information for the selected collar and its most recent readings. <br>

### `src/hooks/useCowReadings.js`

Loads readings from the backend, groups them by collar, selects the newest reading, creates GPS history trails, and determines whether collars are active. <br>

### `src/services/api.js`

Contains the frontend functions used to request readings from the FastAPI backend. <br>