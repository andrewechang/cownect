
import { useEffect, useRef } from 'react'
import L from 'leaflet'

import {
  MapContainer,
  Marker,
  Polyline,
  TileLayer,
  useMap,
  useMapEvents,
} from 'react-leaflet'

import 'leaflet/dist/leaflet.css'

function FocusOnCow({ selectedCow }) {
  const map = useMap()

  useEffect(() => {
    if (!selectedCow) return

    if (selectedCow.latitude == null ||
        selectedCow.longitude == null) return

    const lat = Number(selectedCow.latitude)
    const lng = Number(selectedCow.longitude)

    if (!Number.isFinite(lat) ||
        !Number.isFinite(lng)) return

    map.flyTo(
      [lat, lng],
      17,
      {
        animate: true,
        duration: 1.25,
      }
    )
  }, [map, selectedCow?.collar_id])

  return null
}

// The first time collar positions are known, zoom the
// map to show all of them.
function FitToCows({ cows }) {
  const map = useMap()
  const done = useRef(false)

  useEffect(() => {
    if (done.current) return

    const points = cows
      .map((cow) => [Number(cow.latitude), Number(cow.longitude)])
      .filter(([lat, lng]) =>
        Number.isFinite(lat) && Number.isFinite(lng) &&
        !(lat === 0 && lng === 0)
      )

    if (points.length === 0) return

    done.current = true
    map.fitBounds(points, { padding: [60, 60], maxZoom: 17 })
  }, [map, cows])

  return null
}

function MapClickHandler({ onClearSelection }) {
  useMapEvents({
    click: () => onClearSelection(),
  })

  return null
}

function CollarMarker({ cow, onSelectCow, active }) {
  if (cow.latitude == null ||
      cow.longitude == null) return null

  const lat = Number(cow.latitude)
  const lng = Number(cow.longitude)

  if (!Number.isFinite(lat) ||
      !Number.isFinite(lng)) return null

  // Escape collar IDs before placing them in
  // Leaflet's HTML-based marker icon.
  const safeId = String(cow.collar_id)
    .replaceAll('&', '&amp;')
    .replaceAll('<', '&lt;')
    .replaceAll('>', '&gt;')
    .replaceAll('"', '&quot;')
    .replaceAll("'", '&#39;')

  const labeledIcon = L.divIcon({
    className: 'collar-marker',
    html: `
      <div class="collar-marker-content">
        <span class="collar-marker-dot"
          style="background:${active ? '#ef233c' : '#89928b'}">
        </span>
        <span class="collar-marker-label">
          ${safeId}
        </span>
      </div>
    `,
    iconSize: [100, 46],
    iconAnchor: [50, 12],
  })

  return (
    <Marker
      position={[lat, lng]}
      icon={labeledIcon}
      eventHandlers={{
        click: (event) => {
          L.DomEvent.stopPropagation(
            event.originalEvent
          )
          onSelectCow(cow)
        },
      }}
    />
  )
}

export default function CowMap({
  cows,
  histories,
  selectedCow,
  onSelectCow,
  onClearSelection,
  isActive,
}) {
  const defaultCenter = [33.7175, -117.8311]

  return (
    <MapContainer
      center={defaultCenter}
      zoom={15}
      className="cow-map"
    >
      <TileLayer
        attribution="&copy; OpenStreetMap contributors"
        url="https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png"
      />

      <FitToCows cows={cows} />

      <FocusOnCow selectedCow={selectedCow} />

      <MapClickHandler
        onClearSelection={onClearSelection}
      />

      {cows.map((cow) => {
        const id = String(cow.collar_id)
        const history = histories[id] ?? []

        const positions = history.map((reading) => [
          Number(reading.latitude),
          Number(reading.longitude),
        ])

        return (
          <Polyline
            key={`${id}-trail`}
            positions={positions}
            pathOptions={{
              color: '#ef233c',
              weight: 3,
              opacity: 0.5,
            }}
          />
        )
      })}

      {cows.map((cow) => (
        <CollarMarker
          key={cow.collar_id}
          cow={cow}
          active={isActive(cow)}
          onSelectCow={onSelectCow}
        />
      ))}
    </MapContainer>
  )
}
